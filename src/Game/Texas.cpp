#include "Texas.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

// ======================================================
//  内部实现全部封装在本文件中：牌、牌堆、评估器、状态机、UI
//  头文件仅暴露：TexasDuelResult / runTexasMiniGame / runTexasDuelOneHand
// ======================================================

// -------------------- RNG（测试可复现） --------------------
static std::mt19937& globalRng() {
    static std::mt19937 rng = []{
        const char* s = std::getenv("TEXAS_SEED");
        if (s) {
            try { return std::mt19937{ static_cast<unsigned>(std::stoul(s)) }; }
            catch(...) {}
        }
        return std::mt19937{ std::random_device{}() };
    }();
    return rng;
}
static bool randPct(int p) {
    std::uniform_int_distribution<int> d(1,100);
    return d(globalRng()) <= p;
}

// -------------------- 基础牌型 --------------------
static const char* RANK_STR = "..23456789TJQKA";

enum class Suit { Clubs=0, Diamonds=1, Hearts=2, Spades=3 };

struct Card {
    int  rank{2};           // 2..14 (14 = A)
    Suit suit{Suit::Clubs};
    Card() = default;
    Card(int r, Suit s) : rank(r), suit(s) {}
    std::string toString() const {
        static const char* suits[] = {"♣","♦","♥","♠"};
        std::string s;
        s += RANK_STR[rank];
        s += suits[(int)suit];
        return s;
    }
};

struct Deck {
    std::vector<Card> cards;
    Deck(){ reset(); }
    void reset() {
        cards.clear();
        cards.reserve(52);
        for (int r = 2; r <= 14; ++r)
            for (int s = 0; s < 4; ++s)
                cards.emplace_back(r, (Suit)s);
    }
    void shuffle() {
        std::shuffle(cards.begin(), cards.end(), globalRng());
    }
    Card deal() {
        Card c = cards.back();
        cards.pop_back();
        return c;
    }
};

// -------------------- 玩家/行动/底池 --------------------
enum class ActionType { Fold, CheckCall, Raise };

struct Action_2 {
    ActionType type{ActionType::Fold};
    int amount{0}; // Raise 到的目标注（本轮目标总投入）
    Action_2() = default;
    Action_2(ActionType t, int a=0) : type(t), amount(a) {}
};

struct Player_2 {
    int id{-1};
    std::string name{"Player"};
    bool isAI{false};
    bool folded{false};              // 本手是否弃牌
    int stack{1000};                 // 现有筹码
    int seat{-1};                    // 座位
    int contributionThisRound{0};    // 本下注轮已投入
    Card hole[2];                    // 手牌两张
};

struct Pot {
    int amount{0};
    void clear(){ amount = 0; }
    void add(int x){ amount += x; }
};

// -------------------- 牌力评估 --------------------
enum Category { HighCard=1, OnePair, TwoPair, Trips, Straight, Flush, FullHouse, Quads, StraightFlush };

struct HandValue {
    int category{(int)HighCard};
    std::vector<int> ranks; // 用于踢脚比较的序列（降序）
    bool operator<(HandValue const& o) const {
        if (category != o.category) return category < o.category;
        return ranks < o.ranks;
    }
};

static HandValue evaluate7(const std::array<Card,7>& cards) {
    std::array<int,15> rcnt{};               // rank 2..14
    std::array<std::vector<int>,4> suitRanks{};
    std::set<int> distinct;

    for (auto &c: cards) {
        rcnt[c.rank]++;
        suitRanks[(int)c.suit].push_back(c.rank);
        distinct.insert(c.rank);
    }
    for (int s=0; s<4; ++s)
        std::sort(suitRanks[s].begin(), suitRanks[s].end(), std::greater<int>());

    auto straightTop = [](const std::set<int>& rs)->int {
        std::set<int> S = rs;
        if (S.count(14)) S.insert(1); // A 也可作 1
        int run=0, best=0, prev=-100;
        for (int r=14; r>=1; --r) if (S.count(r)) {
            run = (prev==r+1) ? (run+1) : 1;
            if (run>=5) best = std::max(best, r+4);
            prev = r;
        }
        return best;
    };

    // 同花顺？
    for (int s=0; s<4; ++s) {
        if ((int)suitRanks[s].size() >= 5) {
            std::set<int> fs(suitRanks[s].begin(), suitRanks[s].end());
            int top = straightTop(fs);
            if (top>0) return HandValue{(int)StraightFlush, {top}};
        }
    }

    // 统计组牌
    std::vector<std::pair<int,int>> cnt; // {数量, 点数}
    for (int r=14; r>=2; --r) if (rcnt[r]>0) cnt.push_back({rcnt[r], r});
    std::sort(cnt.begin(), cnt.end(), [](auto&a, auto&b){
        if (a.first != b.first) return a.first > b.first;
        return a.second > b.second;
    });

    if (!cnt.empty() && cnt[0].first==4) {
        int quad = cnt[0].second, kicker=0;
        for (int r=14;r>=2;--r) if (r!=quad && rcnt[r]){ kicker=r; break; }
        return HandValue{(int)Quads, {quad, kicker}};
    }
    if (cnt.size()>=2 && cnt[0].first==3 && cnt[1].first>=2) {
        return HandValue{(int)FullHouse, {cnt[0].second, cnt[1].second}};
    }
    for (int s=0;s<4;++s) if ((int)suitRanks[s].size()>=5) {
        std::vector<int> top5;
        for (int r: suitRanks[s]) { top5.push_back(r); if ((int)top5.size()==5) break; }
        return HandValue{(int)Flush, top5};
    }
    int top = straightTop(distinct);
    if (top>0) return HandValue{(int)Straight, {top}};
    if (!cnt.empty() && cnt[0].first==3) {
        int trips = cnt[0].second; std::vector<int> ks;
        for (int r=14;r>=2;--r) if (r!=trips && rcnt[r]){ ks.push_back(r); if ((int)ks.size()==2) break; }
        return HandValue{(int)Trips, {trips, ks[0], ks[1]}};
    }
    if (cnt.size()>=2 && cnt[0].first==2 && cnt[1].first==2) {
        int p1=cnt[0].second, p2=cnt[1].second, kicker=0;
        for (int r=14;r>=2;--r) if (r!=p1 && r!=p2 && rcnt[r]){ kicker=r; break; }
        return HandValue{(int)TwoPair, {p1,p2,kicker}};
    }
    if (!cnt.empty() && cnt[0].first==2) {
        int pr = cnt[0].second; std::vector<int> ks;
        for (int r=14;r>=2;--r) if (r!=pr && rcnt[r]){ ks.push_back(r); if ((int)ks.size()==3) break; }
        return HandValue{(int)OnePair, {pr, ks[0], ks[1], ks[2]}};
    }
    std::vector<int> highs;
    for (int r=14;r>=2;--r) if (rcnt[r]){ highs.push_back(r); if ((int)highs.size()==5) break; }
    return HandValue{(int)HighCard, highs};
}

// -------------------- Bot 牌力估计（蒙特卡洛） --------------------
static bool cardEq(const Card& a, const Card& b){ return a.rank==b.rank && a.suit==b.suit; }
static std::vector<Card> fullDeck52(){
    std::vector<Card> v; v.reserve(52);
    for(int r=2;r<=14;++r) for(int s=0;s<4;++s) v.emplace_back(r,(Suit)s);
    return v;
}
static inline void removeKnown(std::vector<Card>& pool, const Card& c){
    pool.erase(std::remove_if(pool.begin(), pool.end(),
                [&](const Card& x){ return cardEq(x,c); }), pool.end());
}
static inline void removeKnown(std::vector<Card>& pool, const std::vector<Card>& cs){
    for (auto& c: cs) removeKnown(pool, c);
}
/** 估计当前街（基于己方两张 + 已知公共牌）的胜率 P(赢) + 0.5 * P(平) */
static double estimateWinProb(const Card selfHole[2], const std::vector<Card>& knownBoard, int samples){
    std::vector<Card> pool = fullDeck52();
    removeKnown(pool, selfHole[0]);
    removeKnown(pool, selfHole[1]);
    removeKnown(pool, knownBoard);

    int boardMissing = 5 - (int)knownBoard.size();
    if (boardMissing < 0) boardMissing = 0;

    double wins=0, ties=0, total=0;

    std::array<Card,7> self7{};
    std::array<Card,7> opp7{};

    for (int t=0; t<samples; ++t){
        if ((int)pool.size() < 2 + boardMissing) break;

        std::shuffle(pool.begin(), pool.end(), globalRng());
        Card oppHole[2] = { pool[0], pool[1] };

        std::vector<Card> finalBoard = knownBoard;
        for (int i=0;i<boardMissing;i++) finalBoard.push_back(pool[2+i]);

        self7[0]=selfHole[0]; self7[1]=selfHole[1];
        for (int i=0;i<5;i++) self7[2+i] = finalBoard[i];

        opp7[0]=oppHole[0]; opp7[1]=oppHole[1];
        for (int i=0;i<5;i++) opp7[2+i] = finalBoard[i];

        auto hvSelf = evaluate7(self7);
        auto hvOpp  = evaluate7(opp7);

        if (hvOpp < hvSelf) wins += 1.0;
        else if (hvSelf < hvOpp) {}
        else ties += 1.0;

        total += 1.0;
    }

    if (total <= 0) return 0.5;
    return (wins + 0.5*ties)/total;
}

// -------------------- UI 快照（内部使用） --------------------
enum class Street { Preflop=0, Flop, Turn, River, Showdown };

struct GameStateSnapshot {
    std::vector<std::string> playerNames;
    std::vector<int> stacks;
    std::vector<bool> folded;
    int buttonSeat{-1};
    int smallBlind{10}, bigBlind{20};
    int pot{0};
    std::vector<std::string> holeForViewer; // 当前行动者看到自己的两张
    std::vector<std::string> community;     // 公牌
    int currentBet{0};       // 本轮目标注
    int minRaiseSize{0};     // 本轮最小加注幅度
    int minToCall{0};        // 当前行动者需要补齐
    int currentPlayerSeat{-1};
    bool awaitingAction{false};
    Street street{Street::Preflop};
    std::string lastLog;
};

// -------------------- Texas 引擎主体 --------------------
class Game {
public:
    explicit Game(int seats) : seats_(std::max(2, seats)) { players_.reserve(seats_); }

    void setLogger(std::function<void(const std::string&)> fn){ logger_ = std::move(fn); }
    void setOnStateChanged(std::function<void(const GameStateSnapshot&)> fn){ onState_ = std::move(fn); }
    void setBotPolicy(std::function<Action_2(const Game&, const Player_2&, int)> fn){ botPolicy_ = std::move(fn); }

    int addPlayer(const std::string& name, int buyin, bool isAI){
        if ((int)players_.size() >= seats_) return -1;
        Player_2 p;
        p.id = ++nextId_;
        p.name = name;
        p.isAI = isAI;
        p.stack = buyin;
        p.seat = (int)players_.size();
        players_.push_back(p);
        return p.id;
    }

    void setBlinds(int sb, int bb) { smallBlind_ = std::max(1, sb); bigBlind_ = std::max(smallBlind_*2, bb); }

    void startHand(){
        deck_.reset(); deck_.shuffle();
        for (auto& p : players_) { p.folded = (p.stack<=0); p.contributionThisRound = 0; }
        pot_.clear();
        street_ = Street::Preflop;
        community_.clear();
        actionsThisStreet_ = 0;
        actionsSinceRaise_ = 0;

        for (auto &p : players_) if (!p.folded) { p.hole[0]=deck_.deal(); p.hole[1]=deck_.deal(); }

        button_ = (button_ + 1) % players_.size();
        int sbSeat = nextActiveSeatFrom(button_);
        int bbSeat = nextActiveSeatFrom(sbSeat);

        // 盲注
        postBlind(players_[sbSeat], smallBlind_);
        postBlind(players_[bbSeat], bigBlind_);
        currentBet_ = bigBlind_;
        lastRaiseSize_ = bigBlind_;

        currentPlayer_ = nextActiveSeatFrom(bbSeat);
        lastRaiser_   = bbSeat;
        awaitingAction_ = true;

        pushState("新手牌开始。");
    }

    void advanceToNextAction() {
        if (!awaitingAction_) return;

        if (!canActAtSeat(currentPlayer_)) { toNextPlayer(); return; }

        auto &p = players_[currentPlayer_];
        int need = currentBet_ - p.contributionThisRound;

        if (p.isAI) {
            Action_2 botAct = botPolicy_ ? botPolicy_(*this, p, need)
                                         : defaultBotAction(p, need);
            submitAction(p.id, botAct);
        } else {
            return; // 人类玩家在外层 UI 提交
        }
    }

    void submitAction(int playerId, const Action_2& act){
        if (!awaitingAction_) return;
        if (players_[currentPlayer_].id != playerId) return;

        auto &p = players_[currentPlayer_];
        std::ostringstream os;

        switch (act.type) {
            case ActionType::Fold:
                p.folded = true;
                os << p.name << " 弃牌";
                actionsThisStreet_++;
                actionsSinceRaise_++;
                toNextPlayer(true);
                break;
            case ActionType::CheckCall: {
                int need = currentBet_ - p.contributionThisRound;
                int callAmt = std::min(need, p.stack);
                payFrom(p, callAmt);
                pot_.add(callAmt);
                os << p.name << (need>0 ? " 跟注 " : " 过牌 ") << (need>0 ? std::to_string(callAmt) : "");
                actionsThisStreet_++;
                actionsSinceRaise_++;
                toNextPlayer();
                break;
            }
            case ActionType::Raise: {
                int minRaise = minRaiseSize();
                int needToCall = currentBet_ - p.contributionThisRound;

                // 若筹码不足以跟注，视为跟注/全下
                if (p.stack <= needToCall) {
                    payFrom(p, needToCall);
                    pot_.add(needToCall);
                    actionsThisStreet_++;
                    actionsSinceRaise_++;
                    os << p.name << " 全下跟注 " << needToCall;
                    toNextPlayer();
                    break;
                }

                int desiredTarget = std::max(act.amount, currentBet_ + minRaise);
                int maxReachable = p.contributionThisRound + p.stack;
                int raiseTo = std::min(desiredTarget, maxReachable);
                int totalPay = raiseTo - p.contributionThisRound;
                payFrom(p, totalPay);
                pot_.add(totalPay);

                int raiseSize = raiseTo - currentBet_;
                bool legalRaise = raiseSize >= minRaise;

                currentBet_ = std::max(currentBet_, raiseTo);

                if (legalRaise) {
                    lastRaiseSize_ = raiseSize;
                    lastRaiser_ = currentPlayer_;
                    actionsSinceRaise_ = 0;
                    os << p.name << " 加注到 " << currentBet_;
                } else {
                    // 不足最小加注幅度：按跟注/全下处理，不重新开启行动
                    actionsSinceRaise_++;
                    os << p.name << " 全下补注到 " << currentBet_;
                }

                actionsThisStreet_++;
                toNextPlayer();
                break;
            }
        }
        pushState(os.str());
        checkRoundEndOrShowdown();
    }

    GameStateSnapshot snapshot() const {
        GameStateSnapshot s;
        for (auto &p: players_) {
            s.playerNames.push_back(p.name);
            s.stacks.push_back(p.stack);
            s.folded.push_back(p.folded);
        }
        s.buttonSeat = button_;
        s.smallBlind = smallBlind_;
        s.bigBlind   = bigBlind_;
        s.pot        = pot_.amount;

        for (auto &c: community_) s.community.push_back(c.toString());

        if (currentPlayer_>=0) {
            s.holeForViewer = { players_[currentPlayer_].hole[0].toString(),
                                players_[currentPlayer_].hole[1].toString() };
        }

        s.currentBet = currentBet_;
        s.minRaiseSize = minRaiseSize();
        if (currentPlayer_>=0)
            s.minToCall = std::max(0, currentBet_ - players_[currentPlayer_].contributionThisRound);
        s.currentPlayerSeat = currentPlayer_;
        s.awaitingAction    = awaitingAction_;
        s.street            = street_;
        s.lastLog           = lastLog_;
        return s;
    }

    bool isHandOver() const { return street_==Street::Showdown && !awaitingAction_; }
    const std::vector<Player_2>& players() const { return players_; }
    const std::vector<Card>& community() const { return community_; }
    Street street() const { return street_; }
        int potAmount() const { return pot_.amount; }
    int currentBet() const { return currentBet_; }
    int minRaiseSize() const {
        // 若还没人下注，本轮最小加注额 = 大盲
        // 若已有下注，则至少要等于上一段有效加注幅度，且不低于大盲
        return (currentBet_ == 0)
               ? bigBlind_
               : std::max(bigBlind_, lastRaiseSize_);
    }
    int bigBlind() const { return bigBlind_; }
    int smallBlind() const { return smallBlind_; }
    std::string awardString() const { return awardMsg_; }
    bool canStartAnotherHand() const { int alive=0; for (auto&p:players_) if (p.stack>0) alive++; return alive>=2; }

    void printRevealAll() const {
        if (street_ != Street::Showdown) return;
        std::cout << "\n=== 摊牌（Reveal） ===\n";
        std::cout << "公牌: ";
        for (auto &c: community_) std::cout << c.toString() << " ";
        std::cout << "\n";
        for (auto &p: players_) {
            std::cout << p.name << " 手牌: " << p.hole[0].toString() << " " << p.hole[1].toString();
            if (p.folded) std::cout << "  (已弃)";
            std::cout << "\n";
        }
        std::cout << awardMsg_ << "\n";
        std::cout << "=====================\n";
    }

private:
    int seats_{2};
    std::vector<Player_2> players_;
    int nextId_{0};

    Deck deck_;
    Pot pot_;
    std::vector<Card> community_;
    int button_{-1};

    int smallBlind_{10}, bigBlind_{20};
    int currentPlayer_{-1};
    int lastRaiser_{-1};
    int currentBet_{0};
    int lastRaiseSize_{20}; // 上一次有效加注幅度（用于最小加注额）
    bool awaitingAction_{false};
    Street street_{Street::Preflop};

    int actionsThisStreet_{0}; // 该街发生的动作数（用于“至少行动过一次再切街”）
    int actionsSinceRaise_{0};  // 自上次有效加注后已行动的人数

    std::function<void(const std::string&)> logger_{};
    std::function<void(const GameStateSnapshot&)> onState_{};
    std::string lastLog_{}, awardMsg_{};
    std::function<Action_2(const Game&, const Player_2&, int)> botPolicy_{};

    Action_2 defaultBotAction(const Player_2& p, int need){
        int samples = 500;
        if (const char* s = std::getenv("TEXAS_SAMPLES")) {
            try { samples = std::max(50, std::min(3000, (int)std::strtol(s,nullptr,10))); } catch(...) {}
        }

        std::vector<Card> knownBoard = community_;
        double winProb = estimateWinProb(p.hole, knownBoard, samples); // 0..1
        double potSize = (double)pot_.amount;
        double potOdds = (need>0) ? ((double)need / (potSize + need)) : 0.0;

        // 根据当前街道收紧阈值，河牌更谨慎
        double tighten = 0.0;
        switch (street_) {
            case Street::Flop:     tighten = 0.03; break;
            case Street::Turn:     tighten = 0.05; break;
            case Street::River:    tighten = 0.07; break;
            default: break;
        }
        double strong = 0.72 - tighten; // 进入激进加注的胜率阈值
        double medium = 0.58 - tighten * 0.6; // 轻度进攻阈值

        bool shortStack = (p.stack <= bigBlind_ * 4);
        int minRaise = minRaiseSize();  // 使用当前局面下的最小加注额
        auto raiseTo = [&](int mult){
            return currentBet_ + std::max(minRaise, mult * minRaise);
        };

        bool semiBluff = (!shortStack && potOdds < 0.35 && winProb > 0.34 && winProb < medium && randPct(18));
        double margin = winProb - potOdds;

        // ---- 可选择过牌的场景 ----
        if (need <= 0) {
            if (winProb >= strong) {
                int mult = (winProb > strong + 0.12) ? 4 : 3;
                if (shortStack) mult = std::min(mult, 2);
                int target = (winProb > 0.90 && randPct(18)) ? (1<<30) : raiseTo(mult);
                return Action_2(ActionType::Raise, target);
            }
            if (winProb >= medium) {
                int mult = (street_ == Street::Preflop) ? 2 : 1;
                return Action_2(ActionType::Raise, raiseTo(mult));
            }
            if (semiBluff) return Action_2(ActionType::Raise, raiseTo(1));
            return Action_2(ActionType::CheckCall, 0);
        }

        // ---- 需要补注 ----
        if (p.stack <= need) {
            return (margin >= 0.06) ? Action_2(ActionType::CheckCall, 0)
                                    : Action_2(ActionType::Fold, 0);
        }

        if (winProb >= strong) {
            int mult = (winProb > 0.82) ? 3 : 2;
            if (shortStack) mult = 1;
            int target = (winProb > 0.90 && randPct(15)) ? (1<<30) : raiseTo(mult);
            return Action_2(ActionType::Raise, target);
        }

        if (winProb >= medium) {
            if (margin > 0.12) return Action_2(ActionType::Raise, raiseTo(2));
            return Action_2(ActionType::CheckCall, 0);
        }

        if (semiBluff && margin > -0.03) {
            return Action_2(ActionType::Raise, raiseTo(1));
        }
        if (margin >= -0.02 || potOdds < 0.22) {
            return Action_2(ActionType::CheckCall, 0);
        }
        return Action_2(ActionType::Fold, 0);
    }

    // ---- 工具 ----
    bool canActAtSeat(int seat) const {
        const auto& p = players_[seat];
        if (p.folded) return false;
        return p.stack > 0;
    }

    bool noOneCanActThisRound() const {
        for (const auto& p : players_) {
            if (p.folded) continue;
            if (p.stack > 0) return false;
        }
        return true; // 全部 0 筹码（全下）
    }

    int nextActiveSeatFrom(int seat) const {
        int n=(int)players_.size();
        for (int i=1; i<=n; ++i) {
            int s = (seat + i) % n;
            if (!players_[s].folded) return s;
        }
        return seat;
    }

    void payFrom(Player_2& p, int amt){
        int d = std::min(amt, p.stack);
        p.stack -= d;
        p.contributionThisRound += d;
    }

    void postBlind(Player_2& p, int blind){
        int pay = std::min(blind, p.stack);
        p.stack -= pay;
        p.contributionThisRound = pay;
        pot_.add(pay);
        currentBet_ = std::max(currentBet_, p.contributionThisRound);
    }

    void toNextPlayer(bool /*skipFoldedOnly*/ = false) {
        // 若只剩 1 名未弃牌者 -> 直接结束
        int alive=0, lastSeat=-1;
        for (size_t i=0;i<players_.size();++i) if (!players_[i].folded){ alive++; lastSeat=(int)i; }
        if (alive <= 1) { awaitingAction_ = false; showdown(true); return; }

        // 找下一位“未弃牌且有筹码”的玩家
        int n = (int)players_.size();
        int found = -1;
        for (int step=1; step<=n; ++step) {
            int s = (currentPlayer_ + step) % n;
            if (canActAtSeat(s)) { found = s; break; }
        }

        if (found == -1) {
            // 本轮已无人可行动：切街或摊牌
            awaitingAction_ = false;
            if (street_ == Street::River) showdown(false);
            else moveToNextStreet();
            return;
        }

        currentPlayer_ = found;
        awaitingAction_ = true;
    }

    void pushState(const std::string& log){
        lastLog_ = log;
        if (logger_) logger_(log);
        if (onState_) onState_(snapshot());
    }

    bool allPlayersMatched() const {
        for (auto &p : players_) {
            if (p.folded) continue;
            if (p.stack == 0) continue; // 全下玩家不再参与本轮下注匹配
            if (p.contributionThisRound != currentBet_) return false;
        }
        return true;
    }

    void moveToNextStreet(){
        // 结清本轮
        for (auto &p: players_) p.contributionThisRound = 0;
        currentBet_ = 0;
        lastRaiser_ = -1;
        actionsSinceRaise_ = 0;
        lastRaiseSize_ = bigBlind_;

        switch (street_) {
            case Street::Preflop:
                community_.push_back(deck_.deal());
                community_.push_back(deck_.deal());
                community_.push_back(deck_.deal());
                street_ = Street::Flop;
                break;
            case Street::Flop:
                community_.push_back(deck_.deal());
                street_ = Street::Turn;
                break;
            case Street::Turn:
                community_.push_back(deck_.deal());
                street_ = Street::River;
                break;
            default:
                break;
        }

        actionsThisStreet_ = 0; // 新一街开始

        currentPlayer_ = nextActiveSeatFrom(button_);
        if (!canActAtSeat(currentPlayer_) || noOneCanActThisRound()) {
            if (street_ == Street::River) { awaitingAction_ = false; showdown(false); }
            else moveToNextStreet();
            return;
        }

        awaitingAction_ = true;
        pushState("进入下一街。");
    }

    void checkRoundEndOrShowdown() {
        if (!awaitingAction_) return;

        // 只剩一人未弃牌 -> 直接结束
        int alive = 0;
        for (auto &p : players_) if (!p.folded) alive++;
        if (alive <= 1) { awaitingAction_ = false; showdown(true); return; }

        // 若所有未弃牌玩家都与当前注持平 且 “本街所有未弃牌者至少各行动过一次”，则切街
        int actionable = 0;
        for (auto &p : players_) if (canActAtSeat(p.seat)) actionable++;

        if (allPlayersMatched() && actionsSinceRaise_ >= actionable) {
            awaitingAction_ = false;
            if (street_ == Street::River) showdown(false);
            else moveToNextStreet();
            return;
        }

        // 或：再也无人能行动（全下）
        if (noOneCanActThisRound()) {
            awaitingAction_ = false;
            if (street_ == Street::River) showdown(false);
            else moveToNextStreet();
        }
    }

    void showdown(bool byFold){
        int winner = -1;
        if (byFold) {
            for (size_t i=0;i<players_.size();++i) if (!players_[i].folded){ winner=(int)i; break; }
        } else {
            HandValue best; bool first=true;
            for (size_t i=0;i<players_.size();++i){
                if (players_[i].folded) continue;
                std::array<Card,7> cc{
                    players_[i].hole[0], players_[i].hole[1],
                    community_[0], community_[1], community_[2], community_[3], community_[4]
                };
                auto hv = evaluate7(cc);
                if (first || best < hv) { best = hv; winner = (int)i; first=false; }
            }
        }
        players_[winner].stack += pot_.amount;

        std::ostringstream os;
        os << players_[winner].name << " 赢得底池 " << pot_.amount << " 筹码。";
        awardMsg_ = os.str();

        street_ = Street::Showdown;
        awaitingAction_ = false;
        pushState("摊牌完成。");
    }
};

// -------------------- 强化学习策略（自博弈训练用） --------------------
struct TrajectoryStep {
    std::array<double,6> feats{};
    int actionIndex{1}; // 0 fold, 1 call, 2 raise
};

class ReinforcePolicy {
public:
    ReinforcePolicy(){
        for (auto &w : weights_) w.fill(0.0);

        if (const char* s = std::getenv("TEXAS_TRAIN_LR")) {
            try { lr_ = std::max(0.001, std::min(0.2, std::stod(s))); } catch(...) {}
        }
        if (const char* s = std::getenv("TEXAS_TRAIN_SAMPLES")) {
            try { samples_ = std::max(40, std::min(600, (int)std::strtol(s,nullptr,10))); } catch(...) {}
        }
    }

    Action_2 operator()(const Game& g, const Player_2& p, int need){
        auto feats = buildFeatures(g, p, need);
        int actionIdx = sampleAction(feats);
        trajectories_[p.id].push_back(TrajectoryStep{feats, actionIdx});

        double winProb = feats[1];
        int minRaise = g.minRaiseSize();
        int minRaise = std::max(20, g.bigBlind());
        int target = g.currentBet() + minRaise;
        if (winProb > 0.82) target = g.currentBet() + minRaise * 3;
        else if (winProb > 0.68) target = g.currentBet() + minRaise * 2;
        if (winProb > 0.93 && randPct(12)) target = 1<<30; // 偶尔全下掩护

        switch (actionIdx) {
            case 0: return Action_2(ActionType::Fold, 0);
            case 2: return Action_2(ActionType::Raise, target);
            default: return Action_2(ActionType::CheckCall, 0);
        }
    }

    void finalizeReward(int playerId, double reward){
        auto it = trajectories_.find(playerId);
        if (it == trajectories_.end()) return;

        baseline_ = 0.9 * baseline_ + 0.1 * reward;
        double advantage = reward - baseline_;

        for (auto &step : it->second) {
            auto probs = actionProbabilities(step.feats);
            for (int a=0; a<3; ++a) {
                double indicator = (a == step.actionIndex) ? 1.0 : 0.0;
                double grad = (indicator - probs[a]) * advantage;
                for (size_t k=0; k<step.feats.size(); ++k) {
                    weights_[a][k] += lr_ * grad * step.feats[k];
                }
                for (double &w : weights_[a]) w *= (1.0 - entropy_); // 轻微正则化
            }
        }

        it->second.clear();
    }

private:
    std::array<double,6> buildFeatures(const Game& g, const Player_2& p, int need) const {
        std::array<double,6> f{};
        double winProb = estimateWinProb(p.hole, g.community(), samples_);
        double potOdds = (need>0) ? ((double)need / (g.potAmount() + need)) : 0.0;
        double stackRatio = g.bigBlind() > 0 ? std::min(5.0, (double)p.stack / g.bigBlind()) : 1.0;
        double streetNorm = std::min(1.0, (double)((int)g.street()) / 4.0);
        double pressure = std::min(1.0, (double)need / (g.bigBlind() * 8 + 1.0));

        f[0] = 1.0;           // bias
        f[1] = winProb;
        f[2] = potOdds;
        f[3] = stackRatio;
        f[4] = streetNorm;
        f[5] = pressure;
        return f;
    }

    std::array<double,3> actionLogits(const std::array<double,6>& feats) const {
        std::array<double,3> logits{0,0,0};
        for (int a=0; a<3; ++a)
            for (size_t k=0; k<feats.size(); ++k)
                logits[a] += weights_[a][k] * feats[k];
        // 轻微的动作先验
        logits[1] += 0.15; // 默认倾向跟注
        logits[2] += 0.05; // 加注轻微提升
        return logits;
    }

    std::array<double,3> actionProbabilities(const std::array<double,6>& feats) const {
        auto logits = actionLogits(feats);
        std::array<double,3> prob{};
        double maxL = std::max({logits[0], logits[1], logits[2]});
        double sum = 0.0;
        for (int i=0;i<3;++i) { prob[i] = std::exp(logits[i]-maxL); sum += prob[i]; }
        for (int i=0;i<3;++i) prob[i] /= (sum>0 ? sum : 1.0);
        return prob;
    }

    int sampleAction(const std::array<double,6>& feats) const {
        auto prob = actionProbabilities(feats);
        std::uniform_real_distribution<double> d(0.0, 1.0);
        double r = d(globalRng());
        double acc = 0.0;
        for (int i=0;i<3;++i){ acc += prob[i]; if (r <= acc) return i; }
        return 1;
    }

    std::array<std::array<double,6>,3> weights_{};
    std::map<int, std::vector<TrajectoryStep>> trajectories_{};
    double lr_{0.03};
    double baseline_{0.0};
    double entropy_{0.002};
    int samples_{200};
};

void runTexasSelfPlayTraining(int episodes, int handsPerEpisode) {
    episodes = std::max(1, episodes);
    handsPerEpisode = std::max(1, handsPerEpisode);

    ReinforcePolicy policy;

    for (int ep=0; ep<episodes; ++ep) {
        Game g(2);
        g.setBotPolicy([&](const Game& game, const Player_2& pl, int need){ return policy(game, pl, need); });

        g.addPlayer("LearnerA", 1000, true);
        g.addPlayer("LearnerB", 1000, true);
        g.setBlinds(10, 20);

        for (int h=0; h<handsPerEpisode; ++h) {
            g.startHand();
            auto start = g.snapshot().stacks;

            while (!g.isHandOver()) {
                auto s = g.snapshot();
                if (s.awaitingAction) g.advanceToNextAction();
            }

            auto fin = g.snapshot();
            const auto& ps = g.players();
            for (size_t seat=0; seat<ps.size(); ++seat) {
                int pid = ps[seat].id;
                double reward = fin.stacks[seat] - start[seat];
                policy.finalizeReward(pid, reward);
            }
        }
    }
}

// -------------------- 控制台 UI 辅助（仅小游戏/手动游玩用；测试不依赖交互） --------------------
static void printState(const GameStateSnapshot& s, int seat){
    std::cout << "\n----------------------------------------\n";
    std::cout << "底池: " << s.pot << " | 当前注: " << s.currentBet << " | 轮次: ";
    switch (s.street) {
        case Street::Preflop: std::cout << "翻前"; break;
        case Street::Flop:    std::cout << "翻牌"; break;
        case Street::Turn:    std::cout << "转牌"; break;
        case Street::River:   std::cout << "河牌"; break;
        case Street::Showdown:std::cout << "摊牌"; break;
    }
    std::cout << "\n公牌: ";
    for (auto &c: s.community) std::cout << c << " ";
    std::cout << "\n你的手牌: ";
    if (!s.holeForViewer.empty()) std::cout << s.holeForViewer[0] << " " << s.holeForViewer[1];
    std::cout << "\n玩家：\n";
    for (size_t i=0;i<s.playerNames.size();++i){
        std::cout << (i==(size_t)seat? "👉 ":"  ")
                  << s.playerNames[i]
                  << (s.folded[i]?"(弃) ":" ")
                  << " | 筹码: " << s.stacks[i] << "\n";
    }
    std::cout << "----------------------------------------\n";
}

static Action_2 askUser(const GameStateSnapshot& s){
    std::cout << "你的操作：1) 弃牌  2) 过/跟("<< s.minToCall <<")  3) 加注  4) All-in\n选择: ";
    int op=0;
    if(!(std::cin >> op)){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return Action_2(ActionType::CheckCall,0);
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    switch (op){
        case 1: return Action_2(ActionType::Fold,0);
        case 2: return Action_2(ActionType::CheckCall,0);
        case 3: {
            int minRaiseTo = s.currentBet + s.minRaiseSize;
            std::cout << "加注到（>= " << minRaiseTo << "）: ";
            int tgt=0;
            if(!(std::cin >> tgt)){
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                tgt = minRaiseTo;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return Action_2(ActionType::Raise, std::max(tgt, minRaiseTo));
        }
        case 4: // All-in：用超大 Raise 目标触发，引擎会自动截断到剩余筹码
            return Action_2(ActionType::Raise, 1<<30);
        default:
            return Action_2(ActionType::Fold,0);
    }
}

// -------------------- 小游戏：自由多手 --------------------
void runTexasMiniGame() {
    Game g(2);
    int humanId = g.addPlayer("你", 1000, false);
    g.addPlayer("BotBob", 1000, true);
    (void)humanId;

    std::cout << "\n========== 德州扑克 ==========\n";
    std::cout << "盲注 10/20，单挑模式。按回车开始...";
    std::cin.get();

    g.setBlinds(10, 20);
    g.startHand();

    while (true) {
        while (true) {
            auto s = g.snapshot();
            if (s.awaitingAction) {
                if (s.currentPlayerSeat>=0 && s.currentPlayerSeat<(int)s.playerNames.size()){
                    bool isAI = (s.currentPlayerSeat>=0 && s.playerNames[s.currentPlayerSeat] == "BotBob");
                    if (isAI) {
                        std::cout << "\n🤖 BotBob 思考中...\n";
                        std::this_thread::sleep_for(std::chrono::milliseconds(200)); // 轻微延时可读性
                        g.advanceToNextAction();
                    } else {
                        printState(s, s.currentPlayerSeat);
                        auto a = askUser(s);
                        g.submitAction(humanId, a);
                    }
                }
            } else {
                if (g.isHandOver()) {
                    g.printRevealAll(); // 展示摊牌信息
                    break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
        }
        if (!g.canStartAnotherHand()) {
            std::cout << "\n游戏结束：有玩家筹码耗尽。\n";
            break;
        }
        std::cout << "\n按回车开始下一手（或输入 q 回车退出）...";
        std::string line; std::getline(std::cin, line);
        if (!line.empty() && (line[0]=='q'||line[0]=='Q')) break;
        g.startHand();
    }

    std::cout << "\n========== 感谢游玩 ==========\n";
}

// -------------------- RPG 联动：打一手就返回 --------------------
TexasDuelResult runTexasDuelOneHand(int playerChips, int enemyChips) {
    int playerStack = std::max(1, playerChips);
    int enemyStack  = std::max(1, enemyChips);

    int smallBlind = 10, bigBlind = 20;
    int effectiveMinStack = std::min(playerStack, enemyStack);
    if (effectiveMinStack < bigBlind) {
        smallBlind = std::max(1, effectiveMinStack / 4);
        bigBlind   = std::max(2, smallBlind * 2);
    }

    Game g(2);
    int humanId = g.addPlayer("你", playerStack, false);
    g.addPlayer("BotBob", enemyStack, true);

    bool humanAllIn = false;

    g.setBlinds(smallBlind, bigBlind);
    g.startHand();

    // 决斗内不需要交互（测试可设 TEXAS_SEED/TEXAS_SAMPLES 控制稳定性）
    while (true) {
        auto s = g.snapshot();
        if (s.awaitingAction) {
            bool isAI = (s.currentPlayerSeat>=0 && s.playerNames[s.currentPlayerSeat] == "BotBob");
            if (isAI) {
                g.advanceToNextAction();
            } else {
                // 若在战斗里也允许玩家交互，请保留以下两行；自动化测试可跳过：
                // auto a = Action_2(ActionType::CheckCall, 0); // 默认选择：不加注
                // g.submitAction(humanId, a);

                // 为了可玩性，保留控制台交互（有 UI 时会走玩家输入）
                printState(s, s.currentPlayerSeat);
                auto a = askUser(s);
                if (a.type == ActionType::Raise && a.amount >= (1<<29)) humanAllIn = true;
                g.submitAction(humanId, a);
            }
        } else {
            if (g.isHandOver()) {
                g.printRevealAll(); // 结束前展示双方底牌与公牌
            }
            break;
        }
    }

    auto fin = g.snapshot();
    int humanSeat = -1;
    for (size_t i=0;i<fin.playerNames.size();++i)
        if (fin.playerNames[i] == "你") { humanSeat = (int)i; break; }

    TexasDuelResult res;
    res.pot         = fin.pot;
    res.playerWon   = (humanSeat>=0 && fin.stacks[humanSeat] > playerStack);
    res.playerAllIn = humanAllIn;
    return res;
}
