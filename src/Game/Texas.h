#ifndef TEXAS_H
#define TEXAS_H

#include <functional>
#include <string>
#include <vector>

// 对外接口：提供一个可嵌入的德州扑克模块（无 main）
// 只需包含 Texas.h，并在构建时链接 Texas.cpp

// -------------------- Basic types --------------------
enum class Suit { Clubs, Diamonds, Hearts, Spades };

struct Card {
    int rank; // 2..14 (11:J,12:Q,13:K,14:A)
    Suit suit;
    Card();
    Card(int r, Suit s);
    std::string toString() const;
};

struct Deck {
    std::vector<Card> cards;
    Deck();
    void reset();
    // 使用 Utils::randInt 做 Fisher-Yates 洗牌，避免独立全局 rng 冲突
    void shuffle();
    Card deal();
};

// -------------------- Player & actions --------------------
enum class ActionType { Fold, Check, Call, Bet, Raise };

struct Action_2 {
    ActionType type;
    int amount; // 对于 Bet / Raise 表示目标或大小
    Action_2(ActionType t = ActionType::Fold, int a = 0);
};

struct Player_2 {
    int id;
    std::string name;
    bool isAI;
    bool active; // 是否还在比赛（筹码>0）
    bool folded; // 本手牌是否弃牌
    int stack;   // 筹码
    int seat;    // 座位编号
    std::vector<Card> hole; // 手牌（2张）
    int contributionThisRound; // 本轮已投入筹码（用于比较 highestBet）

    Player_2(int id_ = 0, std::string n = "", int s = 1000, bool ai = false);
};

// -------------------- Pot & Table --------------------
struct Pot {
    int amount = 0;
    void clear();
    void add(int x);
};

enum class Street { Preflop, Flop, Turn, River, Showdown };

struct TableState {
    std::vector<Card> board; // 公共牌，最多 5 张
    Street street = Street::Preflop;
    int dealerSeat = 0;
    int smallBlind = 10;
    int bigBlind = 20;
};

// -------------------- Hand evaluator --------------------
enum HandCategory { HighCard = 1, OnePair, TwoPair, Trips, Straight, Flush, FullHouse, Quads, StraightFlush };

struct HandValue {
    int category;
    std::vector<int> ranks; // tiebreaker ranks, descending
    bool operator<(HandValue const& o) const;
    bool operator==(HandValue const& o) const;
};

class HandEvaluator {
public:
    // 从 5..7 张牌中评估最佳 5 张手牌，返回 HandValue，可直接比较
    static HandValue evaluate(const std::vector<Card>& cards);
};

// -------------------- Simple AI --------------------
class SimpleAI {
public:
    // 极简规则型 AI：根据手牌分数决定 fold/call/raise/check
    // toCall: 当前需要调用的筹码（>=0）
    // minRaise: 最小加注量 (通常为 big blind)
    static Action_2 decide(const Player_2& p, int toCall, int minRaise, const TableState& table);
};

// -------------------- Game class --------------------
struct GameStateSnapshot {
    std::vector<std::string> playerNames;
    std::vector<int> stacks;
    std::vector<bool> folded;
    std::vector<std::vector<std::string>> holeCards; // 对观察者可选择 revealAll
    std::vector<std::string> board;
    int pot;
    int currentPlayerSeat;
    Street street;
    bool awaitingAction;
};

class Game {
public:
    // 回调：当状态改变或记录日志时调用（UI/宿主可以订阅）
    std::function<void(const GameStateSnapshot&)> onStateChange;
    std::function<void(const std::string&)> onLog;

    Game(int maxPlayers = 6);

    // 玩家管理
    int addPlayer(const std::string& name, int stack = 1000, bool isAI = false);
    void setBlinds(int sb, int bb);

    // 手牌流程
    void startHand();
    void advanceToNextAction(); // 如果当前玩家是 AI，会自动执行
    bool submitAction(int playerId, Action_2 act); // 人类玩家通过外部调用提交动作

    GameStateSnapshot getStateSnapshot(bool revealAll = false) const;
    void setLogger(std::function<void(const std::string&)> f);

private:
    int maxPlayers;
    std::vector<Player_2> players;
    int nextPlayerId;
    Deck deck;
    Pot pot;
    TableState table;
    int currentSeat;
    int highestBet;
    int toCall;
    bool bettingRoundActive;
    bool awaitingAction;

    // internal helpers
    void notifyState();
    void log(const std::string& s);
    int nextSeat(int from, int offset);
    int findSeatByPlayerId(int pid);
    void postBlind(int seat, int amount);
    void collectContribution(Player_2& p, int amount);
    void processAction(int seat, const Action_2& act);
    void advanceSeat();
    void advanceStreet();
    std::string boardToString() const;
    void concludeHand();
};


void printGameUI(const GameStateSnapshot& state);
void printDetailedGameState(const GameStateSnapshot& state, int seatIndex);
Action_2 getUserAction(const GameStateSnapshot& state, int seatIndex);

#endif // TEXAS_H
