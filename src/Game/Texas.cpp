#include "Texas.h"
#include "Utils.h"
#include <algorithm>
#include <array>
#include <set>
#include <sstream>
#include <thread>
#include <iostream>

// -------------------- Card（扑克牌）--------------------
Card::Card() : rank(2), suit(Suit::Clubs) {}
Card::Card(int r, Suit s) : rank(r), suit(s) {}

std::string Card::toString() const {
    static const char* ranks = "..23456789TJQKA";
    static const char* suits_cn[] = {"♣", "♦", "♥", "♠"};
    std::string s;
    s += ranks[rank];
    s += suits_cn[static_cast<int>(suit)];
    return s;
}

// -------------------- Deck（牌堆）--------------------
Deck::Deck() { reset(); }

void Deck::reset() {
    cards.clear();
    cards.reserve(52);
    for (int r = 2; r <= 14; ++r)
        for (int s = 0; s < 4; ++s)
            cards.emplace_back(r, static_cast<Suit>(s));
}

void Deck::shuffle() {
    // 使用 Fisher-Yates 洗牌算法
    int n = static_cast<int>(cards.size());
    for (int i = n - 1; i > 0; --i) {
        int j = Utils::randInt(0, i);
        std::swap(cards[i], cards[j]);
    }
}

Card Deck::deal() {
    if (cards.empty()) return Card();
    Card c = cards.back();
    cards.pop_back();
    return c;
}

// -------------------- Action（行动）--------------------
Action_2::Action_2(ActionType t, int a) : type(t), amount(a) {}

// -------------------- Player（玩家）--------------------
Player_2::Player_2(int id_, std::string n, int s, bool ai)
    : id(id_), name(std::move(n)), isAI(ai), active(true), folded(false),
      stack(s), seat(-1), contributionThisRound(0) {}

// -------------------- Pot（奖池）--------------------
void Pot::clear() { amount = 0; }
void Pot::add(int x) { amount += x; }

// -------------------- HandValue（牌型价值）--------------------
bool HandValue::operator<(HandValue const& o) const {
    if (category != o.category) return category < o.category;
    return ranks < o.ranks;
}

bool HandValue::operator==(HandValue const& o) const {
    return category == o.category && ranks == o.ranks;
}

// -------------------- HandEvaluator（牌型评估器）--------------------
HandValue HandEvaluator::evaluate(const std::vector<Card>& cards) {
    // 统计牌面和花色
    std::array<int, 15> rc{}; rc.fill(0);
    std::array<int, 4> sc{}; sc.fill(0);
    for (auto& c : cards) {
        if (c.rank >= 2 && c.rank <= 14) {
            rc[c.rank]++;
            sc[static_cast<int>(c.suit)]++;
        }
    }

    // 按降序排列的牌面
    std::vector<int> ranksPresent;
    for (int r = 14; r >= 2; --r)
        if (rc[r])
            ranksPresent.push_back(r);

    // 检查同花
    bool isFlush = false;
    Suit flushSuit = Suit::Clubs;
    for (int s = 0; s < 4; ++s) {
        if (sc[s] >= 5) {
            isFlush = true;
            flushSuit = static_cast<Suit>(s);
            break;
        }
    }

    // 同花的牌面（降序）
    std::vector<int> flushRanks;
    if (isFlush) {
        for (auto &c : cards)
            if (c.suit == flushSuit)
                flushRanks.push_back(c.rank);
        std::sort(flushRanks.begin(), flushRanks.end(), std::greater<int>());
    }

    // 顺子检测辅助函数
    auto findStraightTop = [&](const std::vector<int>& ranksVec)->int {
        if (ranksVec.empty()) return 0;
        std::set<int> s(ranksVec.begin(), ranksVec.end());
        std::vector<int> uniq(s.begin(), s.end());
        std::sort(uniq.begin(), uniq.end());

        // A 可以作为 1（最小顺子 A-2-3-4-5）
        if (s.count(14)) uniq.insert(uniq.begin(), 1);

        int bestTop = 0;
        int consec = 1;
        for (size_t i = 1; i < uniq.size(); ++i) {
            if (uniq[i] == uniq[i - 1] + 1) {
                consec++;
                if (consec >= 5) bestTop = uniq[i];
            } else {
                consec = 1;
            }
        }
        return bestTop;
    };

    // 检查同花顺
    if (isFlush) {
        int sfTop = findStraightTop(flushRanks);
        if (sfTop) return HandValue{(int)StraightFlush, {sfTop}};
    }

    // 统计相同牌面的数量
    std::vector<std::pair<int,int>> cnt;
    for (int r = 2; r <= 14; ++r)
        if (rc[r])
            cnt.emplace_back(rc[r], r);

    std::sort(cnt.begin(), cnt.end(), [](auto &a, auto &b){
        if (a.first != b.first) return a.first > b.first;
        return a.second > b.second;
    });

    // 四条
    if (!cnt.empty() && cnt[0].first == 4) {
        int quadRank = cnt[0].second;
        int kicker = 0;
        for (int r = 14; r >= 2; --r)
            if (r != quadRank && rc[r]) {
                kicker = r;
                break;
            }
        return HandValue{(int)Quads, {quadRank, kicker}};
    }

    // 葫芦（三条+对子）
    if (cnt.size() >= 2 && cnt[0].first == 3 && cnt[1].first >= 2) {
        int trips = cnt[0].second;
        int pair = cnt[1].second;
        return HandValue{(int)FullHouse, {trips, pair}};
    }

    // 同花
    if (isFlush) {
        std::vector<int> top5;
        for (int r : flushRanks) {
            if ((int)top5.size() < 5) top5.push_back(r);
        }
        return HandValue{(int)Flush, top5};
    }

    // 顺子
    int straightTop = findStraightTop(ranksPresent);
    if (straightTop) return HandValue{(int)Straight, {straightTop}};

    // 三条
    if (!cnt.empty() && cnt[0].first == 3) {
        int trips = cnt[0].second;
        std::vector<int> kickers;
        for (int r = 14; r >= 2; --r)
            if (r != trips && rc[r]) {
                kickers.push_back(r);
                if ((int)kickers.size() == 2) break;
            }
        std::vector<int> ranks;
        ranks.push_back(trips);
        ranks.insert(ranks.end(), kickers.begin(), kickers.end());
        return HandValue{(int)Trips, ranks};
    }

    // 两对
    if (cnt.size() >= 2 && cnt[0].first == 2 && cnt[1].first == 2) {
        int highp = cnt[0].second;
        int lowp = cnt[1].second;
        int kicker = 0;
        for (int r = 14; r >= 2; --r)
            if (r != highp && r != lowp && rc[r]) {
                kicker = r;
                break;
            }
        return HandValue{(int)TwoPair, {highp, lowp, kicker}};
    }

    // 一对
    if (!cnt.empty() && cnt[0].first == 2) {
        int p = cnt[0].second;
        std::vector<int> kickers;
        for (int r = 14; r >= 2; --r)
            if (r != p && rc[r]) {
                kickers.push_back(r);
                if ((int)kickers.size() == 3) break;
            }
        std::vector<int> ranks;
        ranks.push_back(p);
        ranks.insert(ranks.end(), kickers.begin(), kickers.end());
        return HandValue{(int)OnePair, ranks};
    }

    // 高牌
    std::vector<int> top5;
    for (int r = 14; r >= 2; --r)
        if (rc[r]) {
            top5.push_back(r);
            if ((int)top5.size() == 5) break;
        }
    return HandValue{(int)HighCard, top5};
}

// -------------------- SimpleAI（简单AI）--------------------
static int evaluateHoleStrength_impl(const std::vector<Card>& hole) {
    if (hole.size() < 2) return 0;
    int a = hole[0].rank, b = hole[1].rank;
    int high = std::max(a, b), low = std::min(a, b);
    int score = 0;

    if (high >= 14) score += 4;  // A
    if (high >= 13) score += 3;  // K
    if (high >= 11) score += 2;  // J, Q
    if (high == low) score += 4; // 对子
    if (hole[0].suit == hole[1].suit) score += 1; // 同花
    if (high - low <= 3) score += 2; // 连牌

    return score;
}

Action_2 SimpleAI::decide(const Player_2& p, int toCall, int minRaise, const TableState& table) {
    if (p.folded || p.stack <= 0) return Action_2(ActionType::Fold, 0);

    int affordableCall = std::min(p.stack, toCall);
    int score = evaluateHoleStrength_impl(p.hole);

    if (toCall == 0) {
        if (score >= 5 && p.stack > minRaise)
            return Action_2(ActionType::Bet, std::min(minRaise, p.stack));
        return Action_2(ActionType::Check, 0);
    }

    if (score >= 7 && p.stack > toCall + minRaise)
        return Action_2(ActionType::Raise, std::min(p.stack, toCall + minRaise));

    if (score >= 4 && affordableCall >= toCall)
        return Action_2(ActionType::Call, affordableCall);

    if (toCall <= table.bigBlind)
        return Action_2(ActionType::Call, affordableCall);

    return Action_2(ActionType::Fold, 0);
}

// -------------------- Game（游戏）--------------------
Game::Game(int maxPlayers_) :
    maxPlayers(maxPlayers_),
    nextPlayerId(1),
    deck(),
    pot(),
    table(),
    currentSeat(0),
    highestBet(0),
    toCall(0),
    bettingRoundActive(false),
    awaitingAction(false)
{
    table.smallBlind = 10;
    table.bigBlind = 20;
    deck.reset();
}

int Game::addPlayer(const std::string& name, int stack, bool isAI) {
    if ((int)players.size() >= maxPlayers) return -1;

    int id = nextPlayerId++;
    Player_2 p(id, name, stack, isAI);
    p.seat = static_cast<int>(players.size());
    players.push_back(std::move(p));

    log("玩家加入: " + name + "，筹码: " + std::to_string(stack));
    return id;
}

void Game::setBlinds(int sb, int bb) {
    table.smallBlind = sb;
    table.bigBlind = bb;
    log("盲注设置 - 小盲: " + std::to_string(sb) + "，大盲: " + std::to_string(bb));
}

void Game::startHand() {
    // 重置状态
    pot.clear();
    deck.reset();
    deck.shuffle();
    table.board.clear();
    table.street = Street::Preflop;

    for (auto &p : players) {
        p.hole.clear();
        p.folded = false;
        p.contributionThisRound = 0;
        if (p.stack <= 0) p.active = false;
    }

    // 移动庄家位置
    if (!players.empty()) {
        table.dealerSeat = (table.dealerSeat + 1) % players.size();
        while (!players[table.dealerSeat].active)
            table.dealerSeat = (table.dealerSeat + 1) % players.size();
    }

    // 发底牌
    for (int r = 0; r < 2; ++r)
        for (auto &p : players)
            if (p.active)
                p.hole.push_back(deck.deal());

    // 下盲注
    int sbSeat = nextSeat(table.dealerSeat, 1);
    int bbSeat = nextSeat(table.dealerSeat, 2);
    postBlind(sbSeat, table.smallBlind);
    postBlind(bbSeat, table.bigBlind);

    // 设置当前座位（大盲后的第一位）
    currentSeat = nextSeat(bbSeat, 1);

    // 重置本轮投注
    for (auto &p : players) p.contributionThisRound = 0;
    highestBet = table.bigBlind;
    toCall = 0;
    bettingRoundActive = true;
    awaitingAction = true;
    table.street = Street::Preflop;

    notifyState();
    log("========== 新一局开始 ==========");
    log("庄家位置: " + players[table.dealerSeat].name);
}

void Game::advanceToNextAction() {
    if (!bettingRoundActive) return;
    if (players.empty()) return;

    // 找到下一个未弃牌的活跃玩家
    if (!players[currentSeat].active || players[currentSeat].folded) {
        currentSeat = nextSeat(currentSeat, 1);
        return;
    }

    Player_2 &p = players[currentSeat];
    int playerToCall = highestBet - p.contributionThisRound;

    if (p.isAI) {
        Action_2 a = SimpleAI::decide(p, playerToCall, table.bigBlind, table);
        processAction(p.seat, a);
    } else {
        awaitingAction = true;
        notifyState();
        return; // 等待外部提交动作
    }
}

bool Game::submitAction(int playerId, Action_2 act) {
    int seat = findSeatByPlayerId(playerId);
    if (seat < 0) return false;
    if (!awaitingAction) return false;
    if (players[seat].isAI) return false;

    processAction(seat, act);
    return true;
}

GameStateSnapshot Game::getStateSnapshot(bool revealAll) const {
    GameStateSnapshot s;
    for (auto &p : players) {
        s.playerNames.push_back(p.name);
        s.stacks.push_back(p.stack);
        s.folded.push_back(p.folded);

        std::vector<std::string> hc;
        if (revealAll) {
            for (auto &c : p.hole) hc.push_back(c.toString());
        } else {
            if (p.isAI) {
                hc = {};
            } else {
                for (auto &c : p.hole) hc.push_back(c.toString());
            }
        }
        s.holeCards.push_back(hc);
    }

    for (auto &c : table.board) s.board.push_back(c.toString());
    s.pot = pot.amount;
    s.currentPlayerSeat = currentSeat;
    s.street = table.street;
    s.awaitingAction = awaitingAction;
    return s;
}

void Game::setLogger(std::function<void(const std::string&)> f) {
    onLog = f;
}

void Game::notifyState() {
    if (onStateChange) onStateChange(getStateSnapshot(false));
}

void Game::log(const std::string& s) {
    if (onLog) onLog(s);
    else std::cerr << s << "\n";
}

int Game::nextSeat(int from, int offset) {
    int n = static_cast<int>(players.size());
    if (n == 0) return 0;

    int seat = from;
    for (int i = 0; i < offset; ++i) {
        seat = (seat + 1) % n;
        if (!players[seat].active) {
            --i;
            continue;
        }
    }
    return seat;
}

int Game::findSeatByPlayerId(int pid) {
    for (size_t i = 0; i < players.size(); ++i)
        if (players[i].id == pid)
            return static_cast<int>(i);
    return -1;
}

void Game::postBlind(int seat, int amount) {
    if (seat < 0 || seat >= static_cast<int>(players.size())) return;

    Player_2 &p = players[seat];
    int posted = std::min(p.stack, amount);
    p.stack -= posted;
    p.contributionThisRound += posted;
    pot.add(posted);

    std::string blindType = (amount == table.smallBlind) ? "小盲" : "大盲";
    log(p.name + " 下 " + blindType + " " + std::to_string(posted));
}

void Game::collectContribution(Player_2 &p, int amount) {
    int taken = std::min(p.stack, amount);
    p.stack -= taken;
    p.contributionThisRound += taken;
    pot.add(taken);
}

void Game::processAction(int seat, const Action_2& act) {
    Player_2 &p = players[seat];
    if (p.folded) {
        advanceSeat();
        return;
    }

    int need = highestBet - p.contributionThisRound;

    switch (act.type) {
        case ActionType::Fold:
            p.folded = true;
            log(p.name + " 弃牌");
            break;

        case ActionType::Check:
            if (need != 0) {
                log("无效的过牌；视为跟注");
                collectContribution(p, need);
                break;
            }
            log(p.name + " 过牌");
            break;

        case ActionType::Call: {
            int callAmt = std::min(p.stack, need);
            collectContribution(p, callAmt);
            log(p.name + " 跟注 " + std::to_string(callAmt));
            break;
        }

        case ActionType::Bet: {
            int bet = std::max(act.amount, table.bigBlind);
            bet = std::min(bet, p.stack);
            highestBet = p.contributionThisRound + bet;
            collectContribution(p, bet);
            log(p.name + " 下注 " + std::to_string(bet));
            break;
        }

        case ActionType::Raise: {
            int raiseTo = act.amount;
            if (raiseTo <= highestBet)
                raiseTo = highestBet + table.bigBlind;
            int needToRaise = raiseTo - p.contributionThisRound;
            needToRaise = std::min(needToRaise, p.stack);
            highestBet = p.contributionThisRound + needToRaise;
            collectContribution(p, needToRaise);
            log(p.name + " 加注到 " + std::to_string(highestBet));
            break;
        }
    }

    awaitingAction = false;

    // 检查是否只剩一个活跃玩家
    int activeCount = 0;
    for (auto &pl : players)
        if (pl.active && !pl.folded)
            ++activeCount;

    if (activeCount <= 1) {
        concludeHand();
        return;
    }

    // 检查本轮下注是否完成
    bool roundComplete = true;
    for (auto &pl : players) {
        if (pl.active && !pl.folded) {
            if (pl.contributionThisRound != highestBet) {
                roundComplete = false;
                break;
            }
        }
    }

    if (roundComplete)
        advanceStreet();
    else
        advanceSeat();

    notifyState();
}

void Game::advanceSeat() {
    currentSeat = nextSeat(currentSeat, 1);
}

void Game::advanceStreet() {
    // 重置本轮投注
    for (auto &p : players) p.contributionThisRound = 0;
    highestBet = 0;

    if (table.street == Street::Preflop) {
        // 翻牌（发3张公共牌）
        table.board.push_back(deck.deal());
        table.board.push_back(deck.deal());
        table.board.push_back(deck.deal());
        table.street = Street::Flop;
        log("---------- 翻牌 ----------");
        log("公共牌: " + boardToString());
    } else if (table.street == Street::Flop) {
        // 转牌（发第4张公共牌）
        table.board.push_back(deck.deal());
        table.street = Street::Turn;
        log("---------- 转牌 ----------");
        log("公共牌: " + boardToString());
    } else if (table.street == Street::Turn) {
        // 河牌（发第5张公共牌）
        table.board.push_back(deck.deal());
        table.street = Street::River;
        log("---------- 河牌 ----------");
        log("公共牌: " + boardToString());
    } else if (table.street == Street::River) {
        table.street = Street::Showdown;
        log("---------- 摊牌 ----------");
        concludeHand();
        return;
    }

    // 庄家后第一个活跃座位先行动
    currentSeat = nextSeat(table.dealerSeat, 1);
}

std::string Game::boardToString() const {
    std::string s;
    for (auto &c : table.board)
        s += c.toString() + " ";
    return s;
}

void Game::concludeHand() {
    std::vector<int> contenders;
    for (size_t i = 0; i < players.size(); ++i)
        if (players[i].active && !players[i].folded)
            contenders.push_back(static_cast<int>(i));

    if (contenders.empty()) {
        log("没有参与者，底池保留");
        return;
    }

    HandValue bestVal{0, {}};
    std::vector<int> winners;

    // 评估所有参与者的牌型
    for (int seat : contenders) {
        std::vector<Card> cards = players[seat].hole;
        cards.insert(cards.end(), table.board.begin(), table.board.end());
        HandValue hv = HandEvaluator::evaluate(cards);

        if (winners.empty() || bestVal < hv) {
            bestVal = hv;
            winners = {seat};
        } else if (!(hv < bestVal) && !(bestVal < hv)) {
            winners.push_back(seat); // 平局
        }
    }

    // 显示所有参与者的手牌
    log("\n========== 摊牌结果 ==========");
    for (int seat : contenders) {
        std::string holeStr;
        for (auto &c : players[seat].hole)
            holeStr += c.toString() + " ";
        log(players[seat].name + " 的手牌: " + holeStr);
    }

    // 分配奖池
    int share = (winners.empty() ? 0 : pot.amount / static_cast<int>(winners.size()));
    for (int w : winners)
        players[w].stack += share;

    std::stringstream ss;
    ss << "\n获胜者: ";
    for (size_t i = 0; i < winners.size(); ++i) {
        ss << players[winners[i]].name;
        if (i < winners.size() - 1) ss << ", ";
    }
    ss << "\n每人赢得: " << share << " 筹码";
    ss << "\n底池总额: " << pot.amount;
    log(ss.str());
    log("============================\n");

    pot.clear();
    bettingRoundActive = false;
    awaitingAction = false;
    notifyState();
}

// 打印游戏界面
void printGameUI(const GameStateSnapshot& state) {
    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║              德州扑克 - Texas Hold'em                      ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;

    // 显示底池
    std::cout << "\n💰 底池: " << state.pot << " 筹码" << std::endl;

    // 显示公共牌
    std::cout << "\n📋 公共牌: ";
    if (state.board.empty()) {
        std::cout << "[尚未发牌]";
    } else {
        for (const auto& card : state.board) {
            std::cout << card << " ";
        }
    }
    std::cout << std::endl;

    // 显示阶段
    std::cout << "\n⏱️  当前阶段: ";
    switch (state.street) {
        case Street::Preflop: std::cout << "翻牌前（底牌已发）"; break;
        case Street::Flop: std::cout << "翻牌（3张公共牌）"; break;
        case Street::Turn: std::cout << "转牌（4张公共牌）"; break;
        case Street::River: std::cout << "河牌（5张公共牌）"; break;
        case Street::Showdown: std::cout << "摊牌"; break;
    }
    std::cout << std::endl;

    // 显示玩家信息
    std::cout << "\n┌────────────────────────────────────────────────────────┐" << std::endl;
    for (size_t i = 0; i < state.playerNames.size(); ++i) {
        std::string prefix = "│ ";

        // 当前行动玩家标记
        if ((int)i == state.currentPlayerSeat && state.awaitingAction) {
            prefix = "│►";
        }

        std::cout << prefix << state.playerNames[i];

        // 弃牌标记
        if (state.folded[i]) {
            std::cout << " [已弃牌]";
        }

        std::cout << std::endl;
        std::cout << "│  💵 筹码: " << state.stacks[i];

        // 显示手牌
        std::cout << " | 🎴 手牌: ";
        if (!state.holeCards[i].empty()) {
            for (const auto& card : state.holeCards[i]) {
                std::cout << card << " ";
            }
        } else {
            std::cout << "[🔒隐藏]";
        }
        std::cout << std::endl;

        if (i < state.playerNames.size() - 1) {
            std::cout << "│" << std::endl;
        }
    }
    std::cout << "└────────────────────────────────────────────────────────┘" << std::endl;
}

// 显示详细游戏状态（轮到玩家行动时）
void printDetailedGameState(const GameStateSnapshot& state, int seatIndex) {
    std::cout << "\n" << std::endl;
    std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << std::endl;
    std::cout << "                    💡 轮到你行动！                        " << std::endl;
    std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << std::endl;

    // 显示你的手牌（加强版）
    std::cout << "\n🎴 你的手牌: ";
    if (seatIndex >= 0 && seatIndex < (int)state.holeCards.size()) {
        for (const auto& card : state.holeCards[seatIndex]) {
            std::cout << "[ " << card << " ] ";
        }
    }
    std::cout << std::endl;

    // 显示公共牌
    if (!state.board.empty()) {
        std::cout << "📋 公共牌: ";
        for (const auto& card : state.board) {
            std::cout << "[ " << card << " ] ";
        }
        std::cout << std::endl;
    }

    // 显示你的筹码
    if (seatIndex >= 0 && seatIndex < (int)state.stacks.size()) {
        std::cout << "💵 你的筹码: " << state.stacks[seatIndex] << std::endl;
    }

    std::cout << "💰 当前底池: " << state.pot << std::endl;
}

// 获取用户行动
Action_2 getUserAction(const GameStateSnapshot& state, int seatIndex) {
    std::cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << std::endl;
    std::cout << "📍 请选择你的行动:\n" << std::endl;
    std::cout << "  1️⃣  弃牌 (Fold)   - 放弃这手牌，不再参与" << std::endl;
    std::cout << "  2️⃣  过牌 (Check)  - 不下注，让下家行动（无人下注时可用）" << std::endl;
    std::cout << "  3️⃣  跟注 (Call)   - 跟上其他玩家的下注" << std::endl;
    std::cout << "  4️⃣  下注 (Bet)    - 主动下注（无人下注时）" << std::endl;
    std::cout << "  5️⃣  加注 (Raise)  - 在别人下注基础上加注" << std::endl;
    std::cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << std::endl;

    // 给出建议
    std::cout << "\n💡 提示:" << std::endl;
    if (state.street == Street::Preflop) {
        std::cout << "   - 翻牌前阶段，根据手牌强度决定" << std::endl;
        std::cout << "   - 对子、A-K、同花连牌是强牌" << std::endl;
    } else {
        std::cout << "   - 观察公共牌，判断你的牌型" << std::endl;
        std::cout << "   - 有好牌就加注，一般牌跟注，差牌弃牌" << std::endl;
    }

    std::cout << "\n👉 请输入选项 (1-5): ";

    int choice;
    std::cin >> choice;
    std::cin.ignore(); // 清除换行符

    switch (choice) {
        case 1:
            std::cout << "✅ 你选择了：弃牌" << std::endl;
            return Action_2(ActionType::Fold, 0);

        case 2:
            std::cout << "✅ 你选择了：过牌" << std::endl;
            return Action_2(ActionType::Check, 0);

        case 3: {
            std::cout << "✅ 你选择了：跟注" << std::endl;
            std::cout << "💵 跟注金额 (输入0表示全跟): ";
            int amount;
            std::cin >> amount;
            std::cin.ignore();
            return Action_2(ActionType::Call, amount);
        }

        case 4: {
            std::cout << "✅ 你选择了：下注" << std::endl;
            std::cout << "💵 下注金额: ";
            int amount;
            std::cin >> amount;
            std::cin.ignore();
            if (amount <= 0) {
                std::cout << "⚠️  金额无效，默认下注20" << std::endl;
                amount = 20;
            }
            return Action_2(ActionType::Bet, amount);
        }

        case 5: {
            std::cout << "✅ 你选择了：加注" << std::endl;
            std::cout << "💵 加注到金额（总投注额）: ";
            int amount;
            std::cin >> amount;
            std::cin.ignore();
            if (amount <= 0) {
                std::cout << "⚠️  金额无效，默认加注到40" << std::endl;
                amount = 40;
            }
            return Action_2(ActionType::Raise, amount);
        }

        default:
            std::cout << "❌ 无效选项，默认弃牌" << std::endl;
            return Action_2(ActionType::Fold, 0);
    }
}