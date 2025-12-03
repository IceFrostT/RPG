
#include "Texas.h"

#include <cassert>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif
// ----------- 跨平台设置环境变量（可复现） -----------
static void set_env(const char* key, const char* val) {
#if defined(_WIN32)
    _putenv_s(key, val);
#else
    setenv(key, val, 1);
#endif
}

// 把 std::cin 暂时替换为给定脚本（测试自动化用）
struct ScopedCin {
    std::streambuf* old = nullptr;
    std::istringstream iss;
    explicit ScopedCin(const std::string& script) : iss(script) {
        old = std::cin.rdbuf(iss.rdbuf());
    }
    ~ScopedCin() { std::cin.rdbuf(old); }
};

// 单次脚本化决斗调用；返回结果并记录用时（毫秒）
static TexasDuelResult run_scripted_duel(const std::string& script, long long* elapsed_ms = nullptr) {
    ScopedCin guard(script);
    auto t0 = std::chrono::high_resolution_clock::now();
    TexasDuelResult r = runTexasDuelOneHand();
    auto t1 = std::chrono::high_resolution_clock::now();
    if (elapsed_ms) *elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
    return r;
}

// 生成若干行“2\n”（过/跟）作为脚本
static std::string make_check_call_script(int lines) {
    std::string s;
    s.reserve(lines * 2);
    for (int i = 0; i < lines; ++i) s += "2\n";
    return s;
}

// 把脚本第 1 行设为 All-in（4），其余保持 2（过/跟）
static std::string make_allin_then_cc_script(int total_lines) {
    if (total_lines < 1) total_lines = 1;
    std::string s = "4\n";
    for (int i = 1; i < total_lines; ++i) s += "2\n";
    return s;
}

static void print_header(const std::string& title) {
    std::cout << "\n===== " << title << " =====\n";
}

int main() {
    // 为了测试快速且可复现：设置种子与采样数    // 设置 UTF-8 控制台
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    set_env("TEXAS_SEED", "1234");    // 固定 RNG
    set_env("TEXAS_SAMPLES", "200");  // 适中采样（200~400 都可）

    // 1) 烟雾测试：单次对局（纯过/跟），检查基本不变量
    print_header("SMOKE / 单次对局（纯過/跟）");
    {
        // 给足输入行，确保不会因为输入不足阻塞（这里给 200 行“2”）
        TexasDuelResult r = run_scripted_duel(make_check_call_script(200));
        std::cout << "result: pot=" << r.pot
                  << ", playerWon=" << (r.playerWon ? "true" : "false")
                  << ", playerAllIn=" << (r.playerAllIn ? "true" : "false") << "\n";

        // 合理性断言：底池至少包含盲注（10/20），上限不超过双方总筹码+盲注（保守取 2200）
        assert(r.pot >= 20);
        assert(r.pot <= 2200);
        // 纯过/跟脚本不应触发 All-in 标志
        assert(r.playerAllIn == false);
    }

    // 2) All-in 路径：第一手就 All-in，确保标志与底池范围合理，并且不阻塞/崩溃
    print_header("ALL-IN / 第一行动全下");
    {
        long long ms = 0;
        TexasDuelResult r = run_scripted_duel(make_allin_then_cc_script(200), &ms);
        std::cout << "result: pot=" << r.pot
                  << ", playerWon=" << (r.playerWon ? "true" : "false")
                  << ", playerAllIn=" << (r.playerAllIn ? "true" : "false")
                  << ", elapsed=" << ms << "ms\n";

        assert(r.pot >= 20);
        assert(r.pot <= 2200);
        // 这一脚本应该触发 all-in 标志；如果极端情况下 raise 被规则降级，也不应导致阻塞
        assert(r.playerAllIn == true);
    }

    // 3) 非法输入健壮性：第一行给垃圾输入，其后持续过/跟；不应阻塞，最终能完成一手牌
    print_header("ROBUST / 非法输入回退");
    {
        std::string bad = "foobar\n";          // 非法输入
        std::string rest = make_check_call_script(200);
        TexasDuelResult r = run_scripted_duel(bad + rest);
        std::cout << "result: pot=" << r.pot
                  << ", playerWon=" << (r.playerWon ? "true" : "false")
                  << ", playerAllIn=" << (r.playerAllIn ? "true" : "false") << "\n";
        assert(r.pot >= 20);
        assert(r.pot <= 2200);
    }

    // 4) 稳定性/统计性：批量对局，不应崩溃或超时；胜率应落在（0.2, 0.8）合理区间（不强制严格）
    print_header("STABILITY / 统计 200 次对局");
    {
        const int N = 200;
        int wins = 0, allinCount = 0;
        long long total_ms = 0;

        // 使用“多数过/跟，但每 10 局一次全下”的脚本；可测两条路径
        for (int i = 0; i < N; ++i) {
            std::string script = (i % 10 == 0) ? make_allin_then_cc_script(200)
                                               : make_check_call_script(200);
            long long ms = 0;
            TexasDuelResult r = run_scripted_duel(script, &ms);
            total_ms += ms;
            wins += r.playerWon ? 1 : 0;
            allinCount += r.playerAllIn ? 1 : 0;

            // 基本不变量
            if (!(r.pot >= 20 && r.pot <= 2200)) {
                std::cerr << "[ERROR] Pot out-of-range: " << r.pot << "\n";
                return 1;
            }
        }

        double wr = (double)wins / N;
        std::cout << "runs=" << N
                  << ", winRate=" << std::fixed << std::setprecision(3) << wr
                  << ", allinTriggered=" << allinCount
                  << ", avgElapsed=" << (total_ms / (double)N) << "ms\n";

        // 宽松区间：大样本下 Bob 与“多数过/跟/偶尔全下”的玩家对战，不应极端失衡
        if (wr <= 0.15 || wr >= 0.85) {
            std::cerr << "[WARN] Win rate looks extreme: " << wr << "\n";
        }
    }

    // 5) 性能门槛（可选）：一手牌理论上应在合理时间内完成（取决于 TEXAS_SAMPLES）
    print_header("PERF / 10 次对局耗时估计");
    {
        const int N = 10;
        long long total_ms = 0;
        for (int i = 0; i < N; ++i) {
            long long ms = 0;
            (void)run_scripted_duel(make_check_call_script(200), &ms);
            total_ms += ms;
        }
        std::cout << "avgElapsed=" << (total_ms / (double)N) << "ms (TEXAS_SAMPLES="
                  << (std::getenv("TEXAS_SAMPLES") ? std::getenv("TEXAS_SAMPLES") : "default")
                  << ")\n";
    }

    std::cout << "\n🎉 All tests finished. If you saw no [ERROR], the Texas engine is good to merge.\n";
    return 0;
}
