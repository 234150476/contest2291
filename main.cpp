#include <bitset>
#include <algorithm>
#include <array>
#include <cmath>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <utility>
#include <vector>

struct Agent {
    double q;
    long long out, pin, pout;
    int left, right;
};

struct Move {
    long long cost;
    double gain, risk;
};

#pragma GCC optimize("O3")
int main() {
    using Clock = std::chrono::steady_clock;
    const auto start = Clock::now();
    const auto stop = start + std::chrono::milliseconds(2490);
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);

    int n;
    long long initial, budget;
    if (!(std::cin >> n >> initial >> budget)) return 0;
    std::vector<Agent> a(n);
    double qsum = 0;
    for (auto& x : a) { std::cin >> x.q >> x.out >> x.pin >> x.pout; qsum += x.q; }
    std::vector<std::vector<double>> gain(n, std::vector<double>(n));
    std::vector<std::vector<double>> risk(n, std::vector<double>(n));
    // 矩阵均为非负数，最多三位小数；避免对几十万个元素逐个做本地化转换。
    auto readMatrix = [](std::vector<std::vector<double>>& matrix) {
        std::string token;
        for (auto& row : matrix) for (double& x : row) {
            std::cin >> token;
            int value = 0, divisor = 1;
            bool fractional = false;
            for (char ch : token) {
                if (ch == '.') { fractional = true; continue; }
                value = 10 * value + (ch - '0');
                if (fractional) divisor *= 10;
            }
            x = static_cast<double>(value) / divisor;
        }
    };
    readMatrix(gain);
    readMatrix(risk);
    int m; std::cin >> m;
    std::vector<std::pair<int, int>> edges(m);
    std::vector<std::vector<int>> next(n), prev(n);
    std::vector<int> indegree(n);
    for (auto& [u, v] : edges) {
        std::cin >> u >> v;
        --u; --v;
        next[u].push_back(v);
        prev[v].push_back(u);
        ++indegree[v];
    }
    for (auto& x : a) std::cin >> x.left >> x.right;

    const auto rawWindow=a;
    std::queue<int> q;
    for (int i = 0; i < n; ++i) if (!indegree[i]) q.push(i);
    std::vector<int> topo;
    std::vector<int> deg = indegree;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        topo.push_back(u);
        for (int v : next[u]) if (--deg[v] == 0) q.push(v);
    }
    for (int u : topo) for (int v : next[u])
        a[v].left = std::max(a[v].left, a[u].left + 1);
    for (int z = n - 1; z >= 0; --z) {
        int u = topo[z];
        for (int v : next[u]) a[u].right = std::min(a[u].right, a[v].right - 1);
    }


    auto measure = [&](const std::vector<int>& order, std::vector<int>& position,
                       long long& cost, double& g, double& e) {
        position.resize(n);
        for (int k = 0; k < n; ++k) position[order[k]] = k;
        long long context = initial; cost = 0; g = 0; e = 0;
        for (int k = 0; k < n; ++k) {
            int u = order[k];
            cost += a[u].pin * context + a[u].pout * a[u].out;
            context += a[u].out;
            if (k + 1 < n) g += gain[u][order[k + 1]], e += risk[u][order[k + 1]];
        }
    };
    auto objective = [&](long long cost, double g, double e) {
        double quality = qsum + g;
        if (qsum + 100.0 * (n - 1) == 0) return -static_cast<double>(cost) / budget - 0.002 * e;
        if (quality <= 0) return -1e100 - static_cast<double>(cost) / budget - 0.002 * e;
        return std::log(quality) - static_cast<double>(cost) / budget - 0.002 * e;
    };

    std::vector<int> position(n), best;
    const double riskScale = 0.002 * (qsum + 85 * (n - 1));
    if (n <= 22) {
        double bestValue = -1e100;
        struct BeamState {
            std::uint64_t mask = 0;
            int last = -1;
            long long cost = 0;
            double g = 0;
            double e = 0;
            double rank = -1e100;
            std::array<unsigned char, 22> order{};
        };
        std::vector<std::uint64_t> predecessorMask(n, 0);
        for (int v = 0; v < n; ++v) {
            for (int u : prev[v]) predecessorMask[v] |= (std::uint64_t{1} << u);
        }
        const std::uint64_t maskSize = std::uint64_t{1} << n;
        std::vector<long long> outputSum(maskSize, 0);
        for (std::uint64_t mask = 1; mask < maskSize; ++mask) {
            const std::uint64_t bit = mask & (~mask + 1);
            const int u = static_cast<int>(__builtin_ctzll(bit));
            outputSum[mask] = outputSum[mask ^ bit] + a[u].out;
        }
        // 已排集合决定下一步的上下文。逆推每个集合能合法排完的最低剩余成本。
        std::vector<long long> remaining(maskSize, budget + 1);
        remaining.back() = 0;
        std::vector<unsigned> eligible(n + 1);
        for (int u = 0; u < n; ++u)
            for (int k = a[u].left; k <= a[u].right; ++k) eligible[k] |= 1u << u;
        for (int mask = int(maskSize) - 2; mask >= 0; --mask) {
            const int place = 1 + __builtin_popcount(unsigned(mask));
            const long long ctx = initial + outputSum[mask];
            for (unsigned avail = eligible[place] & ~unsigned(mask); avail; avail &= avail - 1) {
                const int u = __builtin_ctz(avail);
                if (predecessorMask[u] & ~std::uint64_t(mask)) continue;
                const auto& x = a[u];
                long long cost = ctx * x.pin + x.out * x.pout + remaining[mask | (1 << u)];
                remaining[mask] = std::min(remaining[mask], cost);
            }
        }
        const int beamLimit = n <= 18 ? 9000 : 6000;
        // Different prefixes expose the future trade-off differently.  Keep
        // risk-heavy and gain-heavy beams as well as the true objective beam;
        // the final candidate is always selected by the official objective.
        const std::array<double, 9> rankRisk = {
            0.0000, 0.0010, 0.0020, 0.0035, 0.0050, 0.0100, 0.0200, 0.0350, 0.0600
        };
        for (double riskWeight : rankRisk) {
            std::vector<BeamState> beam(1), expanded;
            for (int pos = 0; pos < n; ++pos) {
                expanded.clear();
                expanded.reserve(beam.size() * 4);
                for (const BeamState& state : beam) {
                    for (int u = 0; u < n; ++u) {
                        const std::uint64_t bit = std::uint64_t{1} << u;
                        if (state.mask & bit) continue;
                        const int place = pos + 1;
                        if (place < a[u].left || place > a[u].right) continue;
                        if ((predecessorMask[u] & ~state.mask) != 0) continue;
                        const long long nextCost = state.cost
                            + a[u].pin * (initial + outputSum[state.mask])
                            + a[u].pout * a[u].out;
                        const long long lowerCost = nextCost + remaining[state.mask | bit];
                        if (lowerCost > budget) continue;
                        BeamState nextState = state;
                        nextState.mask |= bit;
                        nextState.last = u;
                        nextState.cost = nextCost;
                        if (state.last >= 0) {
                            nextState.g += gain[state.last][u];
                            nextState.e += risk[state.last][u];
                        }
                        nextState.order[pos] = u;
                        const double quality = qsum + nextState.g;
                        const double qualityTerm = riskWeight >= 0.035
                            ? 0.0 : (quality > 0 ? std::log(quality) : -1e100);
                        const double costTerm = riskWeight >= 0.060
                            ? 0.0 : -static_cast<double>(lowerCost) / budget;
                        nextState.rank = qualityTerm + costTerm - riskWeight * nextState.e;
                        expanded.push_back(nextState);
                    }
                }
                if (expanded.empty()) break;
                if (static_cast<int>(expanded.size()) > beamLimit) {
                    std::nth_element(expanded.begin(), expanded.begin() + beamLimit,
                                     expanded.end(), [](const BeamState& lhs, const BeamState& rhs) {
                                         return lhs.rank > rhs.rank;
                                     });
                    expanded.resize(beamLimit);
                }
                std::sort(expanded.begin(), expanded.end(), [](const BeamState& lhs, const BeamState& rhs) {
                    return lhs.rank > rhs.rank;
                });
                beam.swap(expanded);
            }
            for (const BeamState& state : beam) {
                if (state.mask != maskSize - 1) continue;
                std::vector<int> order(n);
                for (int k = 0; k < n; ++k) order[k] = state.order[k];
                const double value = objective(state.cost, state.g, state.e);
                if (best.empty() || value > bestValue) {
                    bestValue = value;
                    best = order;
                }
            }
        }
    }

    if (n > 22) {
        struct RefCandidate {
            std::vector<int> p;
            long long cost = 0;
            double g = 0, e = 0, f = -1e100;
        };
        std::vector<unsigned char> forbidden(n * n, 0);
        struct Arc { double gain, risk; };
        std::vector<Arc> arcs(n * n);
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v) arcs[u * n + v] = {gain[u][v], risk[u][v]};
        for (auto [u, v] : edges) forbidden[v * n + u] = 1;
        // 密集依赖中，若从 u 到 v 至少隔一个节点，两端按任一方向都不能相邻。
        if (m >= 4 * n) {
            std::vector<unsigned char> reach(n * n);
            for (int i = n - 1; i >= 0; --i) {
                int u = topo[i];
                for (int v : next[u]) {
                    reach[u * n + v] = 1;
                    for (int w = 0; w < n; ++w) if (reach[v * n + w]) {
                        reach[u * n + w] = 1;
                        forbidden[u * n + w] = forbidden[w * n + u] = 1;
                    }
                }
            }
        }
        std::mt19937 refRng(2291);
        auto evaluate = [&](const std::vector<int>& order) {
            RefCandidate c;
            c.p = order;
            measure(order, position, c.cost, c.g, c.e);
            c.f = objective(c.cost, c.g, c.e);
            return c;
        };
        std::vector<RefCandidate> refStarts;
        std::vector<std::vector<int>> refSeen;
        std::vector<double> costKey(n);
        for (int u = 0; u < n; ++u) costKey[u] = std::log1p(static_cast<double>(a[u].out) / a[u].pin);
        for (int attempt = 0; attempt < 48; ++attempt) {
            std::vector<int> deg = indegree, order;
            int last = -1;
            bool ok = true;
            const double beta = 0.5 * (attempt % 12);
            for (int pos = 1; pos <= n; ++pos) {
                int chosen = -1;
                double bestKey = 1e100;
                for (int u = 0; u < n; ++u) {
                    if (deg[u] || a[u].left > pos || pos > a[u].right) continue;
                    double key = (a[u].right - pos)
                        + beta * costKey[u]
                        + 0.25 * (refRng() * (1.0 / 4294967296.0));
                    if (last >= 0 && attempt > 0) key += (attempt % 4)
                        * (arcs[last * n + u].risk - 0.02 * arcs[last * n + u].gain);
                    if (key < bestKey) bestKey = key, chosen = u;
                }
                if (chosen < 0) { ok = false; break; }
                order.push_back(chosen);
                deg[chosen] = -1;
                for (int v : next[chosen]) --deg[v];
                last = chosen;
            }
            if (!ok || std::find(refSeen.begin(), refSeen.end(), order) != refSeen.end()) continue;
            refSeen.push_back(order);
            refStarts.push_back(evaluate(order));
        }
        if (refStarts.empty()) {
            std::vector<int> deg = indegree, order;
            for (int pos = 1; pos <= n; ++pos) {
                int chosen = -1;
                for (int u = 0; u < n; ++u) {
                    if (deg[u] || a[u].left > pos || pos > a[u].right) continue;
                    if (chosen < 0 || a[u].right < a[chosen].right) chosen = u;
                }
                if (chosen < 0) break;
                order.push_back(chosen); deg[chosen] = -1;
                for (int v : next[chosen]) --deg[v];
            }
            if (static_cast<int>(order.size()) != n) {
                for (int i = 1; i <= n; ++i) std::cout << i << (i == n ? '\n' : ' ');
                return 0;
            }
            refStarts.push_back(evaluate(order));
        }
        std::sort(refStarts.begin(), refStarts.end(), [&](const RefCandidate& x, const RefCandidate& y) {
            if ((x.cost <= budget) != (y.cost <= budget)) return x.cost <= budget;
            return x.cost > budget ? x.cost < y.cost : x.f > y.f;
        });
        RefCandidate refBest = refStarts.front();
        auto refRecord = [&](const RefCandidate& candidate) {
            if (refBest.cost > budget ? candidate.cost < refBest.cost
                                      : (candidate.cost <= budget && candidate.f > refBest.f + 1e-12)) {
                refBest = candidate;
            }
        };
        // 独立链内将相邻的逆序成本比合并，所得块再按总输出 / 总输入单价排序。
        // 合并块保持原有次序；额外位置限制只在排好后检查。
        auto cheapestChains = [&]() {
            for (int u = 0; u < n; ++u)
                if (prev[u].size() > 1 || next[u].size() > 1) return;
            struct Block { int head, tail; long long out, pin; };
            auto earlier = [](const Block& x, const Block& y) {
                return x.out * y.pin < y.out * x.pin;
            };
            std::vector<Block> blocks;
            for (int root = 0; root < n; ++root) if (prev[root].empty()) {
                const int first = static_cast<int>(blocks.size());
                for (int u = root; ; u = next[u][0]) {
                    Block b{u, u, a[u].out, a[u].pin};
                    while (static_cast<int>(blocks.size()) > first && earlier(b, blocks.back())) {
                        const auto& before = blocks.back();
                        b.head = before.head;
                        b.out += before.out;
                        b.pin += before.pin;
                        blocks.pop_back();
                    }
                    blocks.push_back(b);
                    if (next[u].empty()) break;
                }
            }
            std::stable_sort(blocks.begin(), blocks.end(), earlier);
            std::vector<int> order;
            for (const auto& b : blocks) {
                for (int u = b.head; ; u = next[u][0]) {
                    int pos = static_cast<int>(order.size()) + 1;
                    if (a[u].left > pos || pos > a[u].right) return;
                    order.push_back(u);
                    if (u == b.tail) break;
                }
            }
            refRecord(evaluate(order));
        };
        if (refBest.cost > budget) cheapestChains();
        // 窄窗口：同一时刻的每个可用节点占一位。过期时清位，
        // 下一层可以复用这位，最后一个节点则单独保留真实编号。
        auto optimizeWindows = [&]() {
            constexpr int maxWidth = 14;
            std::vector<std::vector<int>> active(n + 1);
            std::vector<int> slot(n), due(n + 1);
            int width = 0;
            for (int pos = 1; pos <= n; ++pos) {
                int occupied = 0;
                for (int u = 0; u < n; ++u) {
                    if (a[u].left > pos || a[u].right < pos) continue;
                    active[pos].push_back(u);
                    if (a[u].left < pos) occupied |= 1 << slot[u];
                }
                width = std::max(width, static_cast<int>(active[pos].size()));
                if (width > maxWidth) return false;
                for (int u : active[pos]) {
                    if (a[u].left == pos) {
                        slot[u] = __builtin_ctz(~static_cast<unsigned>(occupied));
                        occupied |= 1 << slot[u];
                    }
                    if (a[u].right == pos) due[pos] |= 1 << slot[u];
                }
            }
            struct State {
                int mask, last, parent;
                long long context, cost;
                double value;
            };
            struct Trace { int last, parent; };
            std::vector<int> lookup(width * (1 << width), -1);
            std::vector<int> required(n);
            std::vector<std::vector<Trace>> history(n + 1);
            const auto deadline = std::min(stop, Clock::now() + std::chrono::milliseconds(600));
            // 同一层的 mask 决定已排集合和上下文长度。固定质量切点和成本权重后，
            // 每组 (mask, last) 只需保留线性目标最高的前缀。
            auto solve = [&](double quality, double weight, bool cheapestOnly) {
                std::vector<State> layer = {{0, -1, -1, initial, 0, 0.0}}, nextLayer;
                for (int pos = 1; pos <= n; ++pos) {
                    if (Clock::now() >= deadline) return RefCandidate{};
                    int available = 0;
                    int bySlot[maxWidth];
                    for (int u : active[pos]) {
                        available |= 1 << slot[u];
                        bySlot[slot[u]] = u;
                        required[u] = 0;
                        for (int v : prev[u]) if (a[v].right >= pos)
                            required[u] |= 1 << slot[v];
                    }
                    nextLayer.clear();
                    for (int i = 0; i < static_cast<int>(layer.size()); ++i) {
                        const State& s = layer[i];
                        const int forced = due[pos] & ~s.mask;
                        if (forced & (forced - 1)) continue;
                        int options = forced ? forced : (available & ~s.mask);
                        while (options) {
                            const int bit = options & -options;
                            options ^= bit;
                            const int k = __builtin_ctz(static_cast<unsigned>(bit));
                            const int u = bySlot[k];
                            if (required[u] & ~s.mask) continue;
                            const int mask = (s.mask | bit) & ~due[pos];
                            const long long add = a[u].pin * s.context + a[u].pout * a[u].out;
                            const long long cost = s.cost + add;
                            double value = s.value;
                            if (!cheapestOnly) {
                                value -= weight * static_cast<double>(add) / budget;
                                if (s.last >= 0)
                                    value += gain[s.last][u] / quality - 0.002 * risk[s.last][u];
                            }
                            int& id = lookup[mask * width + k];
                            if (id < 0) {
                                id = static_cast<int>(nextLayer.size());
                                nextLayer.push_back({mask, u, i, s.context + a[u].out, cost, value});
                            } else {
                                State& old = nextLayer[id];
                                if (cheapestOnly ? cost < old.cost : value > old.value)
                                    old = {mask, u, i, s.context + a[u].out, cost, value};
                            }
                        }
                    }
                    history[pos].clear();
                    for (const auto& s : nextLayer) {
                        lookup[s.mask * width + slot[s.last]] = -1;
                        history[pos].push_back({s.last, s.parent});
                    }
                    layer.swap(nextLayer);
                }
                if (layer.empty()) return RefCandidate{};
                int bestId = 0;
                for (int i = 1; i < static_cast<int>(layer.size()); ++i) {
                    if (cheapestOnly ? layer[i].cost < layer[bestId].cost
                                     : layer[i].value > layer[bestId].value) bestId = i;
                }
                std::vector<int> order(n);
                for (int pos = n; pos > 0; --pos) {
                    const auto& step = history[pos][bestId];
                    order[pos - 1] = step.last;
                    bestId = step.parent;
                }
                auto result = evaluate(order);
                refRecord(result);
                return result;
            };

            if (refBest.cost > budget) solve(1.0, 0.0, true);
            double target = std::max(1.0, qsum + refBest.g);
            for (int pass = 0; pass < 5; ++pass) {
                auto result = solve(target, 1.0, false);
                if (result.p.empty()) return false;
                if (result.cost > budget) {
                    // 提高成本权重，寻找预算两侧的候选。只用原目标更新可行解。
                    double low = 1.0, high = 2.0;
                    for (int step = 0; step < 12; ++step) {
                        result = solve(target, high, false);
                        if (result.p.empty()) return false;
                        if (result.cost <= budget) break;
                        low = high;
                        high *= 2.0;
                    }
                    for (int step = 0; step < 8; ++step) {
                        double mid = (low + high) / 2;
                        result = solve(target, mid, false);
                        if (result.p.empty()) return false;
                        if (result.cost <= budget) high = mid;
                        else low = mid;
                    }
                    return false;
                }
                const double actual = qsum + result.g;
                // log 的切线是全局上界。最优线性解可行且落在切点时，原目标也最优。
                if (actual == target) return true;
                if (actual <= 0.0) return false;
                target = actual;
            }
            return false;
        };
        if (optimizeWindows()) {
            for (int u : refBest.p) std::cout << u + 1 << ' ';
            std::cout << '\n';
            return 0;
        }
        // 依赖图可由少量路径覆盖时，用每条路径的已取长度编码所有合法前缀。
        auto repairPaths = [&]() {
            if (m < n - 20) return;
            std::vector<int> mate(n,-1), seen(n,-1), child(n,-1);
            auto match = [&](auto&& self, int u, int id) -> bool {
                for (int v : next[u]) if (seen[v] != id) {
                    seen[v] = id;
                    if (mate[v] < 0 || self(self,mate[v],id)) {
                        mate[v] = u;
                        return true;
                    }
                }
                return false;
            };
            for (int u : topo) match(match,u,u);
            for (int v=0; v<n; ++v) if (mate[v]>=0) child[mate[v]]=v;
            std::vector<std::vector<int>> paths;
            std::vector<int> unit, owner(n), index(n);
            int count=1;
            for (int root : topo) if (mate[root]<0) {
                std::vector<int> path;
                for (int u=root; u>=0; u=child[u]) {
                    owner[u]=int(paths.size());
                    index[u]=int(path.size());
                    path.push_back(u);
                }
                unit.push_back(count);
                if (count > 2000000 / (1+int(path.size()))) return;
                count *= 1+int(path.size());
                paths.push_back(std::move(path));
            }
            int w=int(paths.size());
            std::vector<long long> cost(count,budget+1), ctx(count);
            std::vector<int> last(count,-1), taken(w);
            cost[0]=0;
            ctx[0]=initial;
            const auto until=std::min(stop,Clock::now()+std::chrono::milliseconds(430));
            for (int s=0; s<count-1; ++s) {
                if ((s & 2047)==0 && Clock::now()>=until) return;
                if (cost[s]>budget) continue;
                int pos=1;
                for (int k=0; k<w; ++k) {
                    taken[k]=s/unit[k] % (1+int(paths[k].size()));
                    pos+=taken[k];
                }
                for (int k=0; k<w; ++k) {
                    if (taken[k]==int(paths[k].size())) continue;
                    int u=paths[k][taken[k]];
                    if (pos<a[u].left || pos>a[u].right) continue;
                    bool ok=true;
                    for (int v : prev[u])
                        if (taken[owner[v]]<=index[v]) { ok=false; break; }
                    if (!ok) continue;
                    int t=s+unit[k];
                    long long value=cost[s]+ctx[s]*a[u].pin+a[u].out*a[u].pout;
                    if (value<cost[t]) {
                        cost[t]=value;
                        ctx[t]=ctx[s]+a[u].out;
                        last[t]=u;
                    }
                }
            }
            if (cost.back()>budget) return;
            std::vector<int> order(n);
            int s=count-1;
            for (int i=n-1; i>=0; --i) {
                order[i]=last[s];
                s-=unit[owner[order[i]]];
            }
            refRecord(evaluate(order));
        };
        if (refBest.cost>budget) repairPaths();
        std::vector<unsigned char> signal;
        // 若好边比随机噪声更集中在时间上相邻的窗口内，利用这种关联估计顺序。
        int traceKind=-1, traceCut=0;
        auto decode = [&]() {
            if (n > 500) return;
            int cnt[3][201] = {};
            double hit[3][201] = {}, sum = 0, sq = 0;
            auto key = [&](int u, int v, int k) {
                const auto& e = arcs[u*n+v];
                return int(k == 0 ? e.gain : (k == 1 ? 0 : e.gain) + 100*(1-e.risk));
            };
            for (int u=0;u<n;++u) for (int v=0;v<n;++v) if (u!=v) {
                auto& x=a[u];
                auto& y=a[v];
                int overlap=std::min(x.right+1,y.right)-std::max(x.left+1,y.left)+1;
                int area=(x.right-x.left+1)*(y.right-y.left+1);
                double w=std::clamp(double(n*overlap)/area,0.,8.);
                sum+=w;
                sq+=w*w;
                for (int k=0;k<3;++k) {
                    int t=key(u,v,k);
                    ++cnt[k][t];
                    hit[k][t]+=w;
                }
            }
            double mean=sum/(n*(n-1)), var=sq/(n*(n-1))-mean*mean;
            double high=5.;
            int kind=-1, cut=0;
            for (int k=0;k<3;++k) {
                int d=0;
                double s=0;
                for (int t=200;t>0;--t) {
                    if (!cnt[k][t]) continue;
                    d+=cnt[k][t];
                    s+=hit[k][t];
                    if (d>32*n) break;
                    if (d<n/2) continue;
                    double z=(s-d*mean)/std::sqrt(d*std::max(.01,var));
                    int gap=1;
                    while (gap<t && !cnt[k][t-gap]) ++gap;
                    z*=1.+.025*std::min(20,gap-1);
                    if (z>high) high=z,kind=k,cut=t;
                }
            }
            if (kind<0 && var<.01) {
                int d=0;
                for (int t=100;t>0 && d<=2*n;--t) {
                    d+=cnt[0][t];
                    if (d>=n-1 && d<=2*n) {kind=0;cut=t;break;}
                }
            }
            if (kind<0) return;
            if (high>5 && high<3*std::sqrt(n)) traceKind=kind;
            traceCut=cut;
            int pins=0;
            for (auto& x:a) pins+=x.left==x.right;
            if (n>=280 && high>6 && high<3*std::sqrt(n) && pins<=n/50) signal.assign(n*n,0);
            std::vector<std::vector<int>> in(n), out(n), live(n);
            for (int u=0;u<n;++u) {
                for (int j=a[u].left-1;j<a[u].right;++j) live[j].push_back(u);
                for (int v=0;v<n;++v) if (u!=v && !forbidden[u*n+v] &&
                    a[u].left<a[v].right && a[u].right+1>=a[v].left && key(u,v,kind)>=cut) {
                    out[u].push_back(v);
                    in[v].push_back(u);
                    if (!signal.empty()) signal[u*n+v]=1;
                }
            }

            // 原始窗口若有统一的最大半径，较宽窗口的两端可额外限制中心。
            int radius=0;
            for (auto& x:rawWindow) if (x.right-x.left<n-1)
                radius=std::max(radius,(x.right-x.left+1)/2);
            radius+=2+radius/25;
            std::vector<int> low(n),highPos(n);
            for (int u=0;u<n;++u) {
                auto& x=rawWindow[u];
                low[u]=a[u].left-1;
                highPos[u]=a[u].right-1;
                if (x.right-x.left<n-1) {
                    low[u]=std::max(low[u],x.right-radius-1);
                    highPos[u]=std::min(highPos[u],x.left+radius-1);
                }
            }

            // 以节点为变量，把所有可占位置编码为位集。唯一后继也反向限制目标。
            using Mask=std::bitset<500>;
            std::vector<Mask> prefix(n+1);
            for (int j=0;j<n;++j) prefix[j+1]=prefix[j],prefix[j+1].set(j);
            auto until=Clock::now()+std::chrono::milliseconds(105);
            auto solve=[&](auto&& self,std::vector<Mask> d,int depth) -> bool {
                int last=n*n+1;
                std::vector<int> beforeOf(n,-1),afterOf(n,-1);
                for (int round=0;round<100;++round) {
                    if (Clock::now()>=until) return false;
                    Mask any,multi,fixed;
                    int total=0,branch=-1,few=n+1;
                    for (int u=0;u<n;++u) {
                        int k=d[u].count();
                        if (!k) return false;
                        total+=k;
                        if (k==1) {
                            if ((fixed&d[u]).any()) return false;
                            fixed|=d[u];
                        } else if (k<few) branch=u,few=k;
                        multi|=any&d[u];
                        any|=d[u];
                    }
                    if (int(any.count())!=n) return false;
                    if (total==n) {
                        std::vector<int> p(n);
                        for (int u=0;u<n;++u) p[d[u]._Find_first()]=u;
                        for (auto [u,v]:edges) if (d[u]._Find_first()>=d[v]._Find_first()) return false;
                        auto c=evaluate(p);
                        if (c.cost>budget) return false;
                        refRecord(c);
                        return true;
                    }
                    if (last==total) {
                        if (depth>=36 || total>80*n) return false;
                        for (int j=d[branch]._Find_first();j<n;j=d[branch]._Find_next(j)) {
                            if (Clock::now()>=until) return false;
                            auto trial=d;
                            trial[branch].reset().set(j);
                            if (self(self,std::move(trial),depth+1)) return true;
                        }
                        return false;
                    }
                    last=total;
                    for (int u=0;u<n;++u) {
                        if ((d[u]&~multi).any()) {
                            d[u]&=~multi;
                            if (d[u].count()>1) return false;
                        }
                        if (d[u].count()>1) d[u]&=~fixed;
                    }
                    for (int u:topo) {
                        int j=d[u]._Find_first();
                        if (j>=n) return false;
                        for (int v:next[u]) d[v]&=~prefix[j+1];
                    }
                    for (int i=n-1;i>=0;--i) {
                        int u=topo[i],j=a[u].right-1;
                        while (j>=0 && !d[u][j]) --j;
                        if (j<0) return false;
                        for (int v:prev[u]) d[v]&=prefix[j];
                    }
                    for (int u:topo) {
                        Mask before,after;
                        before.set(0);
                        after.set(n-1);
                        int pred=-1,succ=-1;
                        auto add=[](int& id,int u) { id=id==-1?u:-2; };
                        for (int v:in[u]) if (afterOf[v]<0 || afterOf[v]==u) {
                            auto t=d[v]<<1;
                            if ((d[u]&t).any()) add(pred,v),before|=t;
                        }
                        for (int v:out[u]) if (beforeOf[v]<0 || beforeOf[v]==u) {
                            auto t=d[v]>>1;
                            if ((d[u]&t).any()) add(succ,v),after|=t;
                        }
                        d[u]&=before&after;
                        if (pred>=0 && !d[u][0]) {
                            d[pred]&=d[u]>>1;
                            if (afterOf[pred]<0) afterOf[pred]=u,last=n*n+1;
                        }
                        if (succ>=0 && !d[u][n-1]) {
                            d[succ]&=d[u]<<1;
                            if (beforeOf[succ]<0) beforeOf[succ]=u,last=n*n+1;
                        }
                    }
                }
                return false;
            };
            int tails=0;
            for (auto& row:out) tails+=row.empty();
            for (int mode=0;mode<2 && tails<=1;++mode) {
                std::vector<Mask> d(n);
                for (int u=0;u<n;++u) {
                    d[u]=prefix[a[u].right]&~prefix[a[u].left-1];
                    if (!mode) {
                        if (low[u]>highPos[u]) { d[u].reset(); break; }
                        d[u]&=prefix[highPos[u]+1]&~prefix[low[u]];
                    }
                }
                if (solve(solve,std::move(d),0)) return;
            }

        };
        decode();

        // 稀疏协作：沿收益边提议新连接，优先在已有链的边界切开。
        auto isStrong=[&](int u,int v) {return signal.empty() ? gain[u][v]>45 : signal[u*n+v]!=0;};
        std::vector<std::pair<int, int>> strong;
        int active = 0, dense = 0;
        for (int u = 0; u < n && dense <= 8 * n; ++u) {
            for (int v = 0; v < n; ++v) dense += isStrong(u,v);
            bool has = false;
            for (int v = 0; v < n; ++v) if (isStrong(u,v) && u != v && !forbidden[u * n + v] &&
                a[u].left < a[v].right && a[u].right + 1 >= a[v].left) {
                strong.emplace_back(u, v);
                has = true;
            }
            active += has;
        }
        // 固定位置会将可旋转的区域隔开；窄窗口密集时也需要跨区换链。
        int fixed = 0, narrow = 0;
        for (const auto& v : a) {
            fixed += v.left == v.right;
            narrow += v.right - v.left <= 2;
        }
        const bool pinned = fixed || narrow > n/25;
        const bool sparseMode = (m || !signal.empty() || (pinned && refBest.cost <= budget)) && active * 2 >= n && dense <= 8 * n;
        // 先用前缀和与三条边的增量判断是否值得移动，接受后只更新受影响的区间。
        // 三条弧相加时风险至多 3000，低 12 位不会进位；哨兵代表路径首尾。
        const int pitch = n+1;
        std::vector<int> code(pitch*pitch);
        for (int u=0;u<n;++u) for (int v=0;v<n;++v)
            code[u*pitch+v] = int(gain[u][v]*1000+.5)*4096 + int(risk[u][v]*1000+.5);
        struct Gap { long long out, pin; int row, target, lost, regret; };
        std::vector<int> desired(n+1);
        double linkRisk = riskScale;
        int riskPrice = int(linkRisk*16+.5);
        std::vector<Gap> gaps(n+1);
        auto refresh = [&](const std::vector<int>& p, int l, int r) {
            int row = (l ? p[l-1] : n) * pitch;
            long long out=gaps[l].out, pin=gaps[l].pin;
            for (int i=l; i<=r; ++i) {
                int v = i<n ? p[i] : n;
                const int lost = code[row+v], aim = i && i<n ? desired[p[i-1]] : 0;
                const int regret = aim ? ((aim>>12)-(lost>>12))*16 - riskPrice*((aim&4095)-(lost&4095)) : 0;
                gaps[i] = {out,pin,row,v,lost,regret};
                if(i<r) {
                    position[v] = i;
                    out += a[v].out;
                    pin += a[v].pin;
                    row = v*pitch;
                }
            }
        };
        // 固定点会阻断区间旋转。只在超预算时，交换一对可互换的节点以降低成本。
        if (refBest.cost > budget) {
            const auto until = Clock::now() + std::chrono::milliseconds(45);
            std::vector<int> lo(n), hi(n);
            while (refBest.cost > budget && Clock::now() < until) {
                auto& p = refBest.p;
                refresh(p, 0, n);
                // 保留其余位置不动时，前驱和后继给出单点可到达的闭区间。
                for (int i = 0; i < n; ++i) {
                    int u = p[i];
                    lo[i] = a[u].left - 1;
                    hi[i] = a[u].right - 1;
                    for (int v : prev[u]) lo[i] = std::max(lo[i], position[v] + 1);
                    for (int v : next[u]) hi[i] = std::min(hi[i], position[v] - 1);
                }
                long long bestChange = 0;
                int l = -1, r = -1;
                for (int i = 0; i < n; ++i) {
                    const auto& u = a[p[i]];
                    for (int j = i + 1; j <= hi[i]; ++j) if (lo[j] <= i) {
                        const auto& v = a[p[j]];
                        long long dc = v.out * u.pin - u.out * v.pin
                            + (v.out - u.out) * (gaps[j].pin - gaps[i + 1].pin)
                            + (u.pin - v.pin) * (gaps[j].out - gaps[i + 1].out);
                        if (dc < bestChange) bestChange = dc, l = i, r = j;
                    }
                }
                if (l < 0) break;
                std::swap(p[l], p[r]);
                refBest = evaluate(p);
            }
        }

        // 旋转候选共用前缀和，先用对数上界剔除明显不可能接受的移动。
        unsigned randomState = 22736231;
        auto draw = [&](unsigned bound) {
            randomState ^= randomState << 13;
            randomState ^= randomState >> 17;
            randomState ^= randomState << 5;
            return int((std::uint64_t(randomState) * bound) >> 32);
        };
        double logProb[8192];
        for (int i = 0; i < 8192; ++i) logProb[i] = std::log((i + .5) / 8192);
        const double invBudget = 1. / budget;
        double wallPrice=0., cushion=0.;
        int edgeFloor=0;
        auto loan=[&](int c) __attribute__((always_inline)) {
            if(!c) return 0;
            return std::max(0,edgeFloor-((c>>12)*16-riskPrice*(c&4095)));
        };
        auto tryRotate = [&](RefCandidate& candidate, int l, int mid, int r,
                             Move change, double cutoff) __attribute__((noinline)) {
            const auto [deltaCost,deltaGain,deltaRisk] = change;
            const double oldQuality = qsum + candidate.g;
            const double newQuality = oldQuality + deltaGain;
            const double penalty = double(deltaCost) * invBudget + .002*deltaRisk;
            // 临近窗口端点的节点会截断下一步旋转。接受时偏向留出一格余量。
            int walls=0, released=0;
            auto pressure=[&](int u,int old,int dest) {
                if (old<dest) {
                    walls+=dest+1>=a[u].right && old+1<a[u].right;
                    released+=old-1<=a[u].left && dest-1>a[u].left;
                } else {
                    walls+=dest-1<=a[u].left && old-1>a[u].left;
                    released+=old+1>=a[u].right && dest+1<a[u].right;
                }
            };
            for (int i = l; i < mid; ++i) {
                int u = candidate.p[i];
                if (i + 1 + r - mid > a[u].right) return;
                if (wallPrice) pressure(u,i+1,i+1+r-mid);
                if (mid - l <= r - mid)
                    for (int v : next[u]) if (position[v] >= mid && position[v] < r) return;
            }
            for (int j = mid; j < r; ++j) {
                int v = candidate.p[j];
                if (j + 1 - (mid - l) < a[v].left) return;
                if (wallPrice) pressure(v,j+1,j+1-(mid-l));
                if (mid - l > r - mid)
                    for (int u : prev[v]) if (position[u] >= l && position[u] < mid) return;
            }
            const double delta = oldQuality > 0 && newQuality > 0
                ? std::log(newQuality / oldQuality) - penalty
                : objective(candidate.cost + deltaCost, candidate.g + deltaGain, candidate.e + deltaRisk) - candidate.f;
            if (candidate.cost <= budget && delta < cutoff+wallPrice*std::min(2,walls-released)) return;
            std::rotate(candidate.p.begin() + l, candidate.p.begin() + mid, candidate.p.begin() + r);
            refresh(candidate.p, l, r);
            candidate.cost += deltaCost;
            candidate.g += deltaGain;
            candidate.e += deltaRisk;
            candidate.f = oldQuality > 0 && newQuality > 0 ? candidate.f + delta
                : objective(candidate.cost, candidate.g, candidate.e);
            refRecord(candidate);
        };

        // 大图的链式退火：旋转后暂时留下一个断口，用下一次定向提议继续接边。
        const bool currents=n>=200 && !pinned && m && (m>=2*n || n>=250);
        std::vector<int> sale(n+1),bid(n+1);
        int hole=-1;
        constexpr double forgive=.65/16000.;
        std::vector<float> credit;
        auto refMoveBlock = [&](RefCandidate& candidate, int l, int mid, int r, double temp, double relief=0.) __attribute__((always_inline)) {
            const long long deltaCost = (gaps[r].out - gaps[mid].out) * (gaps[mid].pin - gaps[l].pin)
                                      - (gaps[mid].out - gaps[l].out) * (gaps[r].pin - gaps[mid].pin);
            if (candidate.cost <= budget && candidate.cost + deltaCost > budget) return;
            const auto& x = gaps[l];
            const auto& y = gaps[mid];
            const auto& z = gaps[r];
            const int xy=code[x.row+y.target], yz=code[y.row+z.target], zx=code[z.row+x.target];
            const int more=xy+yz+zx;
            const int less = x.lost+y.lost+z.lost;
            const double deltaGain = ((more>>12)-(less>>12))*.001;
            const double deltaRisk = ((more&4095)-(less&4095))*.001;
            const double oldQuality = qsum + candidate.g;
            const double price = double(deltaCost) * invBudget;
            const double penalty = price + 0.002 * deltaRisk;
            double cutoff = temp * logProb[draw(8192)];
            if (relief && candidate.cost<=budget) {
                if(n<350) cutoff+=.65*price*relief;
                cutoff -= relief * (credit[x.row+y.target]+credit[y.row+z.target]+credit[z.row+x.target]
                                  -credit[x.row+x.target]-credit[y.row+y.target]-credit[z.row+z.target]);
            }
            if (cushion && candidate.cost<=budget)
                cutoff+=cushion*(loan(x.lost)+loan(y.lost)+loan(z.lost)-loan(xy)-loan(yz)-loan(zx));

            if (candidate.cost > budget) {
                if (-price < cutoff*.04) return;
            } else if (oldQuality > 0 && deltaGain < (penalty + cutoff) * oldQuality) return;
            tryRotate(candidate,l,mid,r,{deltaCost,deltaGain,deltaRisk},cutoff);
        };
        // 最多保留 16 条有希望的出边；只影响提议，不改变接受条件。
        const int fanout = std::min(16, n - 1);
        struct Picks {
            unsigned short ids[16], count;
            int size() const { return count; }
            bool empty() const { return !count; }
            int operator[](int x) const { return ids[x]; }
        };
        std::vector<Picks> links(n),incoming(n);
        // 两个单点旋转任选其一即可接成 u→v，用较小的正增量估算紧预算下的代价。
        auto rankLinks = [&](double fee) {
            for(auto& row:incoming) row.count=0;
            std::vector<std::array<float,16>> bestIn(n);
            std::vector<int> lo(n),hi(n);
            std::vector<double> merit(n);
            if (fee && currents) {
                for (int u=0;u<n;++u) lo[u]=a[u].left-1,hi[u]=a[u].right;
                for (auto [u,v]:edges) {
                    lo[v]=std::max(lo[v],position[u]+1);
                    hi[u]=std::min(hi[u],position[v]);
                }
            }
            for (int u = 0; u < n; ++u) {
                std::vector<int> row;
                for (int v = 0; v < n; ++v)
                    if (u != v && !forbidden[u * n + v] && a[u].left < a[v].right
                        && a[u].right + 1 >= a[v].left) row.push_back(v);
                for (int v:row) {
                    merit[v] = gain[u][v] - linkRisk * risk[u][v];
                    if (fee) {
                        const auto &x=gaps[position[u]+1], &y=gaps[position[v]];
                        long long d=y.out-x.out, b=y.pin-x.pin;
                        if (!currents) {
                            merit[v] -= fee*std::max(0LL,std::min(a[v].out*b-a[v].pin*d, a[u].pin*d-a[u].out*b));
                            continue;
                        }
                        int i=position[u]+1,j=position[v];
                        long long cv=a[v].out*b-a[v].pin*d, cu=a[u].pin*d-a[u].out*b;
                        bool av=i<j ? lo[v]<=i : hi[v]>=i, au=i<j ? hi[u]>=j : lo[u]<=j;
                        merit[v] -= (6.*std::abs(i-j)/(std::abs(i-j)+5.)) + fee*std::max(0LL,av==au ? std::min(cv,cu) : av ? cv : cu);
                        if (!av && !au) merit[v]-=15.;
                    }
                }
                const int count = std::min(fanout, static_cast<int>(row.size()));
                std::partial_sort(row.begin(), row.begin() + count, row.end(),
                    [&](int x, int y) { return merit[x] > merit[y]; });
                links[u].count = count;
                std::copy_n(row.begin(),count,links[u].ids);
                if(count) desired[u] = code[u*pitch+row[0]];
                // 反向候选：断口另一端也能主动选择新前驱。
                if (fee && currents) for(int v:row) {
                    auto& p=incoming[v];
                    auto& score=bestIn[v];
                    int k=p.count;
                    if (k==16) {
                        if (merit[v]<=score[k-1]) continue;
                        --k;
                    } else ++p.count;
                    while (k && merit[v]>score[k-1]) {
                        p.ids[k]=p.ids[k-1]; score[k]=score[k-1]; --k;
                    }
                    p.ids[k]=u; score[k]=merit[v];
                }
            }
        };
        rankLinks(0);

        // 每条链保持相对顺序。取完两条链的 i、j 个节点后，上下文长度已确定。
        // 只需为每个 (i,j) 保留分别以两条链结尾的最优前缀。
        struct Cell { double score[2]; unsigned char parent[2]; };
        std::vector<Cell> table;
        std::vector<int> color(n), index(n), need(n);
        auto interleave = [&](const RefCandidate& base, int width) {
            std::vector<int> chain[2];
            std::vector<long long> sums[2] = {{0}, {0}};
            int side = refRng() & 1, remaining = 0;
            for (int u : base.p) {
                if (!remaining) {
                    remaining = 1 + static_cast<int>(refRng() % width);
                    side ^= 1;
                }
                --remaining;
                color[u] = side;
                index[u] = static_cast<int>(chain[side].size()) + 1;
                chain[side].push_back(u);
                sums[side].push_back(sums[side].back() + a[u].out);
            }
            for (int u : base.p) {
                need[u] = 0;
                for (int v : prev[u]) if (color[v] != color[u])
                    need[u] = std::max(need[u], index[v]);
            }
            const int rows = static_cast<int>(chain[0].size()) + 1;
            const int cols = static_cast<int>(chain[1].size()) + 1;
            table.resize(rows * cols);
            const double scale = std::max(1.0, qsum + base.g);
            const bool repair = base.cost > budget;
            auto edge = [&](int u, int v) {
                return repair ? 0.0 : gain[u][v] / scale - 0.002 * risk[u][v];
            };
            const double unreachable = -1e90;
            for (int i = 0; i < rows; ++i) {
                for (int j = 0; j < cols; ++j) {
                    Cell& dest = table[i * cols + j];
                    dest.score[0] = dest.score[1] = unreachable;
                    const int pos = i + j;
                    if (!pos) continue;
                    const long long sum = initial + sums[0][i] + sums[1][j];
                    for (int k = 0; k < 2; ++k) {
                        int count = k ? j : i;
                        if (!count) continue;
                        int u = chain[k][count - 1];
                        if (need[u] > pos - count || pos < a[u].left || pos > a[u].right) continue;
                        const double price = double(a[u].pin * (sum - a[u].out)) / budget;
                        if (pos == 1) {
                            dest.score[k] = -price;
                            dest.parent[k] = 0;
                            continue;
                        }
                        int x = i - (k == 0), y = j - (k == 1);
                        const Cell& src = table[x * cols + y];
                        for (int last = 0; last < 2; ++last) {
                            if (src.score[last] == unreachable) continue;
                            const int v = chain[last][(last ? y : x) - 1];
                            const double score = src.score[last] + edge(v, u) - price;
                            if (score > dest.score[k]) {
                                dest.score[k] = score;
                                dest.parent[k] = static_cast<unsigned char>(last);
                            }
                        }
                    }
                }
            }
            // 线性化只用来挑排列；最终用原始对数目标和整数预算重新比较。
            for (int end = 0; end < 2; ++end) {
                if (table.back().score[end] == unreachable) continue;
                int i = rows - 1, j = cols - 1, k = end;
                std::vector<int> order(n);
                for (int t = n - 1; t >= 0; --t) {
                    int last = table[i * cols + j].parent[k];
                    order[t] = k ? chain[1][--j] : chain[0][--i];
                    k = last;
                }
                refRecord(evaluate(order));
            }
        };
        // 宽窗口且预算宽松的稠密图，优先把搜索时间留给多段重接。
        const bool openGraph = m == 0 && n >= 128 && (dense > 8 * n || active == 0) && refBest.cost < budget * .94
            && std::all_of(a.begin(), a.end(), [&](const Agent& x) { return x.left == 1 && x.right == n; });
        const bool swapMode = std::count_if(a.begin(),a.end(),[&](const Agent& x) { return x.right-x.left < n/2; }) > n/6;
        // 保持两段长度不变，交换短块可越过卡住区间旋转的中间窗口。
        const bool anchors = std::count_if(a.begin(),a.end(),[](const Agent& x) {
            return x.left == x.right;
        }) > n/50;
        auto swapFixed = [&](RefCandidate& c, int l, int r, double temp, int chosenLength=0) {
            if (l == n || l == r) return;
            if (l > r) std::swap(l,r);
            const int cap=std::min({r-l,n-r,10});
            int len=1;
            if (chosenLength) len=chosenLength;
            else if (draw(2)) {
                const double scale=.002*(qsum+c.g);
                auto strength=[&](int at) {
                    int u=c.p[at-1], v=c.p[at];
                    return gain[u][v]-scale*risk[u][v];
                };
                for (;len<cap;++len) {
                    if (std::max(strength(l+len),strength(r+len)) < .91*c.g/(n-1)) break;
                    if (!draw(5)) break;
                }
            } else if (!draw(3)) len=1+draw(cap);
            const int x = l + len, y = r + len;
            const long long b = gaps[x].out-gaps[l].out, d = gaps[y].out-gaps[r].out;
            const long long bp = gaps[x].pin-gaps[l].pin, dp = gaps[y].pin-gaps[r].pin;
            const long long dc = d*bp - b*dp + (d-b)*(gaps[r].pin-gaps[x].pin)
                               + (bp-dp)*(gaps[r].out-gaps[x].out);
            if (c.cost+dc > budget) return;
            auto edge = [&](int i,int j) { return code[gaps[i].row+gaps[j].target]; };
            int more = edge(l,r)+edge(x,y), less=gaps[l].lost+gaps[y].lost+gaps[x].lost;
            if (x==r) more += edge(y,l);
            else {
                more += edge(y,x)+edge(r,l);
                less += gaps[r].lost;
            }
            const double dg = ((more>>12)-(less>>12))*.001;
            const double de = ((more&4095)-(less&4095))*.001;
            const double q = qsum + c.g, penalty = dc*invBudget + .002*de;
            const double limit = temp * logProb[draw(8192)];
            if (q <= 0 || dg <= -q || dg < q*(penalty+limit)) return;
            double delta = std::log1p(dg/q) - penalty;
            if (delta < limit) return;
            for (int k=0; k<len; ++k) {
                int u = c.p[l+k], v = c.p[r+k];
                if (r+k+1 > a[u].right || l+k+1 < a[v].left) return;
                for (int w : next[u]) if (position[w]>=x && position[w]<y) return;
                for (int w : prev[v]) if (position[w]>=l && position[w]<r) return;
            }
            std::swap_ranges(c.p.begin()+l,c.p.begin()+x,c.p.begin()+r);
            refresh(c.p,l,y);
            c.cost += dc;
            c.g += dg;
            c.e += de;
            c.f += delta;
            refRecord(c);
        };
        auto completeArc = [&](RefCandidate& c, int i, double temp) {
            int u=c.p[i];
            if (links[u].empty()) return;
            const int j=position[links[u][draw(links[u].size())]];
            if (j==i+1) return;
            int left=-1, split=0, right=0;
            double best=-1e100;
            const double scale=qsum+c.g;
            const double riskPrice = .002*scale, costPrice=1000*scale*invBudget;
            auto tryCut=[&](int l,int m,int r) {
                if (l>=m || m>=r) return;
                if (a[c.p[m-1]].right<r || a[c.p[m]].left>l+1) return;
                long long dc=(gaps[r].out-gaps[m].out)*(gaps[m].pin-gaps[l].pin)
                            -(gaps[m].out-gaps[l].out)*(gaps[r].pin-gaps[m].pin);
                if (c.cost+dc>budget) return;
                const auto& x=gaps[l];
                const auto& y=gaps[m];
                const auto& z=gaps[r];
                const int more=code[x.row+y.target]+code[y.row+z.target]+code[z.row+x.target];
                const int less=x.lost+y.lost+z.lost;
                double key=((more>>12)-(less>>12))-riskPrice*((more&4095)-(less&4095))-costPrice*dc;
                if (key>best) best=key,left=l,split=m,right=r;
            };
            if (i<j) {
                if (a[c.p[j]].left<=i+2) {
                    for (int z=j+1; z<=std::min(n,j+3); ++z) {
                        if (a[c.p[z-1]].left>z-(j-i-1)) break;
                        tryCut(i+1,j,z);
                    }
                }
                if (a[u].right>=j) {
                    for (int z=i; z>=std::max(0,i-2); --z) {
                        if (a[c.p[z]].right<z+j-i) break;
                        tryCut(z,i+1,j);
                    }
                }
            } else {
                for (int k=1; k<=std::min(i-j,3); ++k) {
                    tryCut(j,j+k,i+1);
                    if (i+1-k>j+3) tryCut(j,i+1-k,i+1);
                }
            }
            int v = c.p[j];
            if (left>=0) refMoveBlock(c,left,split,right,temp);
            // 旋转未被接受时，只在两端都没动的情况下尝试同一条边。
            if (swapMode && position[u] == i && position[v] == j && i+1 < n &&
                a[v].left <= i+2 && i+2 <= a[v].right && a[c.p[i+1]].left <= j+1 &&
                j+1 <= a[c.p[i+1]].right) swapFixed(c, i+1, j, temp);
        };
        auto proposeLink = [&](RefCandidate& candidate, int i, double temp, unsigned bits) {
            const auto& row = links[candidate.p[i]];
            if (row.empty()) return;
            const int j = position[row[anchors ? draw(row.size()) : int((bits & 255)*row.size() >> 8)]];
            if (j == i + 1) return;
            const int len = anchors ? (draw(3) ? 1 : 2 + draw(6))
                                    : std::max(1, int(((bits >> 8) & 255) * 18 >> 8) - 10);
            const bool forward = anchors ? draw(2) : (bits & 65536);
            if (j > i) {
                if (forward)
                    refMoveBlock(candidate, i + 1, j, std::min(n, j + len), temp);
                else
                    refMoveBlock(candidate, std::max(0, i + 1 - len), i + 1, j, temp);
            } else {
                const int size = std::min(len, i - j);
                refMoveBlock(candidate, j, forward ? j + size : i + 1 - size, i + 1, temp);
            }
        };
        // 共用一次选边，从两端各试单点和短链；接成目标边后立即换下一条。
        auto chase = [&](RefCandidate& c, int i, double temp, unsigned bits, int focus) {
            bool back=focus>=0 && (!(bits>>31)) && !incoming[c.p[i+1]].empty();
            int source=c.p[i+back];
            const auto& row=back ? incoming[source] : links[source];
            if (row.empty()) return;
            int pick=bits&255;
            if (bits & (1u<<17)) pick=pick*pick>>8;
            int target=row[pick*row.size()>>8];
            if (bits & (1u<<18)) {
                int w=row[((bits>>19)&255)*row.size()>>8];
                auto profit=[&](int h) {
                    int j=position[h]+back;
                    if (j==i+1) return -10000000;
                    int added=back ? code[h*pitch+source] : code[source*pitch+h], lost=gaps[j].lost;
                    return ((added>>12)-(lost>>12))*16-riskPrice*((added&4095)-(lost&4095));
                };
                if (profit(w)>profit(target)) target=w;
            }
            int u=back ? target : source, v=back ? source : target;
            if (back) i=position[u];
            int x=i+1, y=position[v];
            if (x==y) return;
            // x→y 保持不变。前缀和构成的行列式对 x,y,z 的循环移位不变。
            const auto& left=gaps[x];
            const auto& right=gaps[y];
            const long long d=right.out-left.out, b=right.pin-left.pin;
            const double quality=qsum+c.g;
            const int xy=code[left.row+right.target];
            auto value=[&](int edge) { return (edge>>12)*16-riskPrice*(edge&4095); };
            auto worth=[&](int cut,int edge,int to) {
                return cut && to<n ? value(edge)-sale[c.p[cut-1]]-bid[to] : 2000000;
            };
            const int benefit=worth(x,xy,right.target);
            const int prior=focus<0 ? 0 : worth(focus,gaps[focus].lost,gaps[focus].target);
            auto attempt=[&](int l,int mid,int r,int z) __attribute__((always_inline)) {
                if (focus<0 || quality<=0) { refMoveBlock(c,l,mid,r,temp); return; }
                const auto& end=gaps[z];
                long long dc=(end.out-right.out)*b-(end.pin-right.pin)*d;
                if (c.cost+dc>budget) return;
                int yz=code[right.row+end.target], zx=code[end.row+left.target];
                int more=xy+yz+zx, less=left.lost+right.lost+end.lost;
                double dg=((more>>12)-(less>>12))*.001;
                double de=((more&4095)-(less&4095))*.001;
                double limit=temp*logProb[draw(8192)];
                if (cushion) limit+=cushion*(loan(left.lost)+loan(right.lost)+loan(end.lost)-loan(xy)-loan(yz)-loan(zx));
                int v1=worth(y,yz,end.target), v2=worth(z,zx,left.target);
                int weak=std::min({benefit,v1,v2}), debt=weak-prior;
                if (dg<(dc*invBudget+.002*de+limit)*quality+debt*forgive) return;
                int old=c.p[l];
                tryRotate(c,l,mid,r,{dc,dg,de},limit+debt*forgive/quality);
                if (c.p[l]!=old) {
                    int u=l==x ? benefit : l==y ? v1 : v2;
                    int v=mid==x ? benefit : mid==y ? v1 : v2;
                    hole=c.p[(weak==u ? l : weak==v ? r : l+r-mid)-1];
                }
            };
            // x→y 已确定。再选切口 z，令 y→z 或 z→x 也成为高分邻接。
            if (focus>=0) {
                unsigned seed=bits*2654435761U;
                for(int t=0;t<2;++t) {
                    bool pull=(t&1);
                    if (pull ? x==n : y==0) continue;
                    const auto& other=pull ? incoming[c.p[x]] : links[c.p[y-1]];
                    int size=other.size();
                    if (!size) continue;
                    int z=position[other[(seed>>24)*size>>8]]+pull;
                    seed=seed*1664525U+1013904223;
                    if (z==x || z==y) continue;
                    if (x<y ? z>x && z<y : z<y || z>x) continue;
                    int l=std::min({x,y,z}), r=std::max({x,y,z}), m=x+y+z-l-r;
                    if (std::min(m-l,r-m)>7 || a[c.p[m-1]].right<r || a[c.p[m]].left>l+1) continue;
                    attempt(l,m,r,z);
                    if (position[u]!=i || position[v]!=y) return;
                }
            }
            int k=2+int(((bits>>8)&255)*3>>8);
            if (x<y) {
                if (a[v].left<=x+1) {
                    attempt(x,y,y+1,y+1);
                    if (position[v]!=y) return;
                    if (y+k<=n) attempt(x,y,y+k,y+k);
                    if (position[v]!=y) return;
                }
                if (a[u].right>=y) {
                    attempt(i,x,y,i);
                    if (position[u]!=i) return;
                    if (x>=k) attempt(x-k,x,y,x-k);
                    if (position[u]!=i) return;
                }
            } else {
                attempt(y,y+1,x,y+1);
                if (position[u]!=i) return;
                if (x-y>2) attempt(y,x-1,x,x-1);
                if (position[u]!=i) return;
                if (y+k<x-1) {
                    attempt(y,y+k,x,y+k);
                    if (position[u]!=i) return;
                    if (x-k!=y+k) attempt(y,x-k,x,x-k);
                    if (position[u]!=i) return;
                }
            }
            if (swapMode && x<n && a[v].left<=x+1 && x+1<=a[v].right &&
                a[c.p[x]].left<=y+1 && y+1<=a[c.p[x]].right) swapFixed(c,x,y,temp);
        };
        const int nearFixed=std::count_if(a.begin(),a.end(),[](const Agent& x){return x.right-x.left<=8;});
        // 用软转移推断断链两侧的位置，允许任一处跳到弱边。
        [&](){
            if (n<100 || (!anchors && nearFixed*12<n)) return;
            const auto until=Clock::now()+std::chrono::milliseconds(260);
            using V=std::vector<int>;
            using D=std::vector<double>;
            std::vector<V> to(n),back(n),slots(n);
            V fixed(n,-1);
            if (traceKind<0) return;
            auto support=[&](int u,int v) {
                return int(traceKind==0 ? gain[u][v] :
                    (traceKind==1 ? 0 : gain[u][v])+100*(1-risk[u][v]))>=traceCut;
            };
            int count=0, holes=0;
            for (int u=0;u<n;++u) {
                if (a[u].left==a[u].right) fixed[a[u].left-1]=u;
                for (int v=0;v<n;++v) if (u!=v && support(u,v) && !forbidden[u*n+v] &&
                    a[u].left<a[v].right && a[v].left<=a[u].right+1) {
                    to[u].push_back(v);
                    back[v].push_back(u);
                    if (++count>16*n) return;
                }
            }
            for (int u=0;u<n;++u) holes+=to[u].empty()+back[u].empty();
            if (holes*20>n) return;
            int solved=0;
            for (int j=1;j<n;++j) {
                int u=refBest.p[j-1],v=refBest.p[j];
                solved+=support(u,v);
            }
            if (refBest.cost<=budget && solved*100>=99*(n-1)) return;

            int rad=0;
            for (auto& x:rawWindow) if (x.right-x.left<n-1) rad=std::max(rad,(x.right-x.left+1)/2);
            rad+=1+rad/30;
            D prob(n*n),unit(n,1),f(n*n),b(n*n),prefix(n*n),prior(n*n,1);
            for (int u=0;u<n;++u) unit[u]=std::pow(double(a[u].right-a[u].left+1),-0.6);
            for (int j=0;j<n;++j) for (int u=0;u<n;++u)
                if (a[u].left<=j+1 && j+1<=a[u].right && (fixed[j]<0 || u==fixed[j])) {
                    slots[j].push_back(u);
                    auto& x=rawWindow[u];
                    if (x.right-x.left<n-1 && (x.right-rad>j+1 || x.left+rad<j+1)) prior[j*n+u]=.001;
                    if (x.right-x.left>=2 && ((x.left>1 && j+1==x.left) || (x.right<n && j+1==x.right)))
                        prior[j*n+u]*=.02;
                    prob[j*n+u]=unit[u]*prior[j*n+u];
                }
            for (int iter=0;iter<64 && Clock::now()<until;++iter) {
                double weak=.0001/(1+iter);
                for (int rev=0;rev<2;++rev) {
                    const auto& graph=rev?to:back;
                    D& z=rev?b:f;
                    for (int k=0;k<n;++k) {
                        int j=rev?n-1-k:k, t=j*n, h=t+(rev?n:-n);
                        double sum=0;
                        for (int u:slots[j]) {
                            double x=weak;
                            if (k) for (int v:graph[u]) x+=z[h+v];
                            sum+=z[t+u]=x*prob[t+u];
                        }
                        for (int u:slots[j]) z[t+u]/=sum;
                    }
                }
                V due(n+1),deg=indegree,path;
                for (auto& u:a) ++due[u.right];
                D mass(n);
                for (int j=0;j<n;++j) {
                    int t=j*n;
                    double sum=0;
                    for (int u:slots[j]) sum+=f[t+u]=f[t+u]*b[t+u]/prob[t+u];
                    for (int u:slots[j]) mass[u]+=f[t+u]/=sum;
                    std::copy(mass.begin(),mass.end(),prefix.begin()+t);
                    if (int(path.size())!=j) continue;
                    int limit=n,x=-1,s=0;
                    for (int k=j+1;k<=n;++k)
                        if ((s+=due[k])==k-j) {limit=k;break;}
                    double high=-1;
                    for (int u:slots[j]) if (!deg[u] && a[u].right<=limit) {
                        double score=f[t+u];
                        if (j && iter%3) {
                            int v=path.back();
                            score*=support(v,u) ? 20 : 1;
                        }
                        if (score>high) high=score,x=u;
                    }
                    if (x<0) continue;
                    path.push_back(x);
                    --due[a[x].right];
                    deg[x]=-1;
                    for (int v:next[x]) --deg[v];
                }
                if (int(path.size())==n) refRecord(evaluate(path));
                // 对占用太多时隙的节点提价；前驱、后继的累计概率给出可排概率。
                for (int u=0;u<n;++u)
                    unit[u]=std::clamp(unit[u]/std::sqrt(mass[u]+1e-8),1e-5,1e5);
                for (int j=0;j<n;++j) for (int u:slots[j]) {
                    double likelihood=1;
                    for (int v:prev[u]) likelihood*=prefix[(j-1)*n+v]/mass[v];
                    for (int v:next[u]) likelihood*=1-prefix[j*n+v]/mass[v];
                    prob[j*n+u]=prior[j*n+u]*unit[u]*std::sqrt(std::max(1e-10,likelihood))*std::pow(1./std::max(.001,1-f[j*n+u]/mass[u]),0.65);
                }
            }
        }();

        const bool useBand = anchors || (m >= n && dense > 8*n);
        const bool useSeam = true;
        const bool across = anchors || pinned || nearFixed*12>=n;
        const int seamSlice = anchors ? 800 : sparseMode ? 760 : 2680;
        const auto bandEnd = start + std::chrono::milliseconds(openGraph?4460:4480);
        auto deadline = bandEnd - std::chrono::milliseconds(anchors ? 440 : useBand ? 440 : 0);
        const bool light = n>=128 && (dense>8*n || !active) && !anchors && m*2<=n && refBest.cost < budget*.98 &&
            std::count_if(a.begin(),a.end(),[&](const Agent& x) { return x.right-x.left < .65*n; })<=n/3;
        int zeros=0;
        if(sparseMode) for(int i=0;i<n;++i) for(int j=0;j<n;++j)
            zeros+=gain[i][j]<=0;
        const bool disconnected=zeros*100>45*n*n;
        const auto stopSA = start + std::chrono::milliseconds(openGraph ? 210 : light ? 1080 : sparseMode ? (anchors ? 2410 : n>=350 && (disconnected || int(strong.size())<=6*n) ? (disconnected ? 1320 : 1180) : disconnected ? (n<350 ? 1550 : 1320) : 475) : anchors ? 2370 : useSeam ? (n>=280 && nearFixed*12>=n ? 520 : 920) : 2870);
        const bool swarm=disconnected && n<350 && !anchors && refBest.cost<=budget;
        if (sparseMode) {
            const int pairs = static_cast<int>(strong.size());
            // 成链时给弱断口暂记一笔可修复价，降温时逐步恢复真实估价。
            if (swarm || (n>=350 && (disconnected || (!anchors && pairs<=6*n)))) {
                const double rate=.002*(qsum+75*n);
                std::vector<float> send(n),receive(n);
                credit.resize(pitch*pitch);
                if (disconnected) {
                    // 几乎没有背景收益时，对偶迭代估计端点争夺强边的机会成本。
                    for (int u=0;u<n;++u) for(int v=0;v<n;++v)
                        credit[u*pitch+v]=gain[u][v]-rate*risk[u][v]+.17*rate;
                    std::vector<float> give(n),take(n);
                    for (int k=0;k<15;++k) {
                        std::fill(give.begin(),give.end(),0.);
                        std::fill(take.begin(),take.end(),0.);
                        for(auto [u,v]:strong) {
                            float edge=credit[u*pitch+v];
                            give[u]=std::max(give[u],edge-receive[v]);
                            take[v]=std::max(take[v],edge-send[u]);
                        }
                        for(int i=0;i<n;++i) {
                            send[i]=.5f*(send[i]+give[i]);
                            receive[i]=.5f*(receive[i]+take[i]);
                        }
                    }
                    for (int u=0;u<n;++u) for (int v=0;v<n;++v) {
                        auto& x=credit[u*pitch+v];
                        x=isStrong(u,v) ? 0. : (.002/rate)*(.25*(send[u]+receive[v])-x);
                    }
                } else {
                    // 有背景收益时，用同一端点可替换的最佳弱边估价。
                    std::fill(send.begin(),send.end(),-1e9);
                    std::fill(receive.begin(),receive.end(),-1e9);
                    for (int u=0;u<n;++u) for (int v=0;v<n;++v) if (u!=v && !isStrong(u,v) &&
                        !forbidden[u*n+v] && a[u].left<a[v].right && a[u].right+1>=a[v].left) {
                        float y=gain[u][v]-rate*risk[u][v];
                        send[u]=std::max(send[u],y);
                        receive[v]=std::max(receive[v],y);
                    }
                    for (int u=0;u<n;++u) for (int v=0;v<n;++v) if (!isStrong(u,v))
                        credit[u*pitch+v]=std::max(0.,(.5*(send[u]+receive[v])-gain[u][v])*.002/rate+.002*risk[u][v]);
                }
            }
            for (int i = 0; i < pairs; ++i) {
                const auto [u,v] = strong[i];
                double value = gain[u][v] - riskScale * risk[u][v];
                if (value > 70) strong.emplace_back(u,v);
                if (value > 80) strong.emplace_back(u,v);
                if (value > 85) strong.emplace_back(u,v);
            }
            std::vector<RefCandidate> colony;
            if (swarm) {
                colony.push_back(refBest);
                for(int i=1;i<3;++i) {
                    auto& c=refStarts[(i*refStarts.size())/3];
                    colony.push_back(c.cost<=budget ? c : refBest);
                }
            }
            unsigned state = 16704889;
            auto pick = [&](int limit) {
                state ^= state << 13; state ^= state >> 17; state ^= state << 5;
                return int((std::uint64_t(state) * limit) >> 32);
            };
            for (int run = 0; Clock::now() < stopSA; ++run) {
                const int team=swarm ? run%3 : 0, lap=swarm ? run/3 : run;
                if (swarm) refBest=colony[team];
                RefCandidate cur = refBest;
                refresh(cur.p, 0, n);
                auto linked = [&](int b) {
                    return b && b < n && isStrong(cur.p[b-1],cur.p[b]);
                };
                auto head = [&](int b) {
                    while (linked(b)) --b;
                    return b;
                };
                auto tail = [&](int b) {
                    while (linked(b)) ++b;
                    return b;
                };
                // 沿目标边的方向扩展到两端都可断开的等长片段，保留内部强边。
                auto switchEnd=[&](int i,int j,bool backward,double temp) {
                    if (i==j) return;
                    if (backward) --i,--j;
                    if (i<0 || i==n || j<0 || j==n) return;
                    const auto& a1=a[cur.p[i]];
                    const auto& a2=a[cur.p[j]];
                    if (a1.left>j+1 || a1.right<j+1 || a2.left>i+1 || a2.right<i+1) return;
                    int len=1;
                    if (pick(5)) {
                        const int cap=std::min(std::abs(i-j),backward?std::min(i,j)+1:n-std::max(i,j));
                        if (backward) {
                            while (len<cap && (linked(i+1-len)||linked(j+1-len))) ++len;
                            i-=len-1; j-=len-1;
                        } else {
                            while (len<cap && (linked(i+len)||linked(j+len))) ++len;
                        }
                    }
                    swapFixed(cur,i,j,1.3*temp,len);
                };
                // 首轮快速成链，后续轮延长中温搜索，减少在固定链间反复降温。
                const double upper = lap ? (lap % 3 == 1 ? .12 : lap % 3 == 2 ? .19 : .24) : .36;
                for (int phase = 0; phase < 100 && Clock::now() < stopSA; ++phase) {
                    const double temp = upper * std::pow((lap ? .021 : .006) / upper, phase / 99.) / n;
                    const double relief=credit.empty() || (swarm && !team) ? 0. : (team==2 ? .47 : .8)*(phase<58 ? 1. : (99-phase)/41.);
                    for (int it = 0; it < (swarm ? 30 : run ? 58 : 24) * n; ++it) {
                        if (pick(4)) {
                            const auto [u,v] = strong[pick(strong.size())];
                            const int x = position[u] + 1, y = position[v];
                            if (x == y) continue;
                            if (pinned && cur.cost<=budget && pick(3)) {
                                switchEnd(x,y,pick(2),temp);
                                continue;
                            }
                            if (x < y) {
                                if (pick(2)) {
                                    int z = pick(4) ? tail(y+1) : std::min(n, y+1+pick(5));
                                    refMoveBlock(cur, x, y, z, temp, relief);
                                } else {
                                    int z = pick(4) ? head(x-1) : std::max(0, x-1-pick(5));
                                    refMoveBlock(cur, z, x, y, temp, relief);
                                }
                            } else {
                                int z = pick(2) ? tail(y+1) : head(x-1);
                                if (z <= y || z >= x || !pick(4)) z = y+1+pick(x-y-1);
                                refMoveBlock(cur, y, z, x, temp, relief);
                            }
                        } else {
                            int i = pick(n);
                            int j = pick(3) ? std::clamp(i + pick(51) - 25, 0, n-1) : pick(n);
                            if (i > j) std::swap(i,j);
                            if (i == j) continue;
                            if (pinned && cur.cost<=budget && pick(5)) {
                                switchEnd(i,j,pick(2),temp);
                                continue;
                            }
                            int l = head(i), r = tail(j+1);
                            int mid = pick(2) ? tail(i+1) : head(j);
                            if (l < mid && mid < r) refMoveBlock(cur, l, mid, r, temp, relief);
                        }
                    }
                }
                if(swarm) colony[team]=refBest;
                
            }
            for(auto& c:colony) refRecord(c);
            
        }
        // 对比当前后继和该节点能接到的最佳边；只对部分提议偏向损失大的断点。
        auto selectCut = [&](std::uint64_t bits) {
            int i = int((bits & 65535)*n >> 16);
            int k = int(((bits >> 16) & 65535)*n >> 16);
            return ((bits>>56)>=85) & (gaps[k+1].regret>gaps[i+1].regret) ? k : i;
        };
        std::uint64_t stream = 0x61af29d813c710d5ULL;
        auto word = [&]() {
            stream ^= stream >> 12;
            stream ^= stream << 25;
            stream ^= stream >> 27;
            return stream * 0x2545F4914F6CDD1DULL;
        };
        const bool evolve = useBand && !anchors && n>=100;
        std::vector<RefCandidate> pool;
        std::vector<int> mateNext(n);
        auto markEdges = [&](const RefCandidate& c) {
            for (int i=1; i<n; ++i) mateNext[c.p[i-1]]=c.p[i];
            mateNext[c.p.back()]=-1;
        };
        auto distinct = [&](const RefCandidate& c) {
            int need=std::max(3,n/12);
            for (int i=1; i<n; ++i)
                if (mateNext[c.p[i-1]]!=c.p[i] && !--need) return true;
            return false;
        };
        auto offer = [&](const RefCandidate& c) {
            if (c.cost>budget) return;
            markEdges(c);
            auto it=pool.begin();
            while (it!=pool.end() && it->f>=c.f) {
                if (!distinct(*it)) return;
                ++it;
            }
            it=pool.insert(it,c);
            pool.erase(std::remove_if(it+1,pool.end(),[&](const auto& x){return !distinct(x);}),pool.end());
            if (pool.size()>8) pool.pop_back();
        };
        auto partner = [&](const RefCandidate& champion) -> int {
            markEdges(champion);
            int id[8], count=0;
            for (int i=0; i<int(pool.size()); ++i)
                if (distinct(pool[i])) id[count++]=i;
            return count ? id[std::min(draw(count),draw(count))] : -1;
        };
        // 仅在多数节点确有高价值出边时放松早期弱边；低上限或预算吃紧时直接优化真实目标。
        int high=0;
        for(int u=0;u<n;++u) if(links[u].size()) {
            int v=code[u*pitch+links[u][0]];
            high+=((v>>12)*16-riskPrice*(v&4095))>=64*16000;
        }
        const bool bargain=high*2>n && n>=200 && !anchors && m && refBest.cost<.99*budget;
        const auto guidedStart = start + std::chrono::milliseconds(160);
        for (int run = 0; Clock::now() < stopSA; ++run) {
            const bool guided = currents && refBest.cost<=budget ? run>0 || (n>=280 && refBest.cost<.99*budget && (m>=3*n || high*2<=n)) : Clock::now() >= guidedStart;
            if (guided) {
                for (int z = 0; z < 3 && Clock::now() < stopSA; ++z)
                    interleave(refBest, 2 + z * 3);
            }
            RefCandidate candidate = (!currents || refBest.cost>budget) && run % (guided ? 9 : 4) == 3
                ? refStarts[draw(refStarts.size())] : refBest;
            refresh(candidate.p, 0, n);
            if (!anchors && guided && candidate.cost<=budget && m && (currents || run%3==1)) {
                linkRisk = .002*(qsum+candidate.g);
                riskPrice = int(linkRisk*16+.5);
                rankLinks((candidate.cost>=.99*budget ? 3. : 1.)*(qsum+candidate.g)*invBudget);
                if (currents) for (int u=0;u<n;++u) {
                    auto unit=[&](int i,int j) {
                        int v=code[i*pitch+j];
                        return std::max(0,(v>>12)*16-riskPrice*(v&4095));
                    };
                    int top=std::min(2,links[u].size()-1), k=std::min(2,incoming[u].size()-1);
                    sale[u]=top<0 ? 0 : unit(u,links[u][top])/2;
                    bid[u]=k<0 ? 0 : unit(incoming[u][k],u)/2;
                }
                refresh(candidate.p,0,n);
            }
            // 依赖密集时，复用同一条高分边尝试两侧的多个切口。
            const bool volley = m && (m>=2*n || n>=250);
            const int batch = (anchors ? 62 : volley ? 150 : 96) * n + 420;
            const double initialTemp = guided && ((currents && refBest.cost<=budget) || run % 9 != 3)
                ? (currents && run>=2 ? .06 : run % 3 ? .105 : .164) : (run % 2 ? 0.16 : 0.28);
            edgeFloor=53*16000;
            for (int phase = 0; phase < 100 && Clock::now() < stopSA; ++phase) {
                if(bargain && candidate.cost<=budget) {
                    cushion=(.01*51/16000.)/std::max(1.,qsum+candidate.g)*
                        std::clamp((85-phase)/double(85-20),0.,1.);
                } else cushion=0.;
                const double temp = (bargain ? .01*119 : 1.) * initialTemp * std::pow(guided ? (currents ? .115 : .145) : .032, phase / 99.) / n * (guided && currents ? .84 : 1.);
                wallPrice=(currents && guided && m>=2*n) ? (.75)*temp : 0.;
                for (int it = 0; it < batch; ++it) {
                    if ((anchors || nearFixed*12>=n) && candidate.cost <= budget && draw(4)) {
                        int i=draw(n), j;
                        if (guided && draw(2) && !links[candidate.p[i]].empty()) {
                            const auto& row=links[candidate.p[i]];
                            j = position[row[draw(row.size())]];
                            if (draw(2)) ++i;
                            else if (--j < 0) continue;
                            if (i == n) continue;
                        } else {
                            j = draw(4) ? i + draw(61) - 30 : draw(n);
                            if (j < 0 || j >= n) continue;
                        }
                        const auto& u = a[candidate.p[i]];
                        const auto& v = a[candidate.p[j]];
                        if (u.left <= j+1 && u.right >= j+1 && v.left <= i+1 && v.right >= i+1)
                            swapFixed(candidate,i,j,temp);
                        continue;
                    }
                    // 固定点多时使用原先逐次随机的窗口搜索；其余实例成组扫描。
                    if (anchors) {
                        if (guided && draw(2)) {
                            int i = draw(n);
                            if (draw(3)) {
                                auto regret = [&](int j) {
                                    int u=candidate.p[j];
                                    if (j+1==n || links[u].empty()) return 0.;
                                    const auto& x=arcs[u*n+links[u][0]];
                                    const auto& y=arcs[u*n+candidate.p[j+1]];
                                    return x.gain-y.gain-.002*(qsum+candidate.g)*(x.risk-y.risk);
                                };
                                int k=draw(n);
                                if (regret(k)>regret(i)) i=k;
                            }
                            if (candidate.cost<=budget && !draw(3)) completeArc(candidate,i,temp);
                            else proposeLink(candidate,i,temp,0);
                        } else {
                            int len=1;
                            if (!draw(3)) len+=draw(8);
                            int gap=1+draw(std::min(n-len, !draw(3)?n:24));
                            int l=draw(n-len-gap+1);
                            refMoveBlock(candidate,l,l+(draw(2)?len:gap),l+len+gap,temp);
                        }
                        continue;
                    }
                    if (guided && (it & 8)) {
                        auto bits = word();
                        int cut = selectCut(bits);
                        if (volley) {
                            int focus=-1;
                            if (currents && candidate.cost<=budget) {
                                if (hole>=0 && (bits&31) && position[hole]+1<n) cut=position[hole];
                                else hole=-1;
                                if (cut+1<n) focus=cut+1;
                            }
                            chase(candidate,cut,temp,unsigned(bits>>32),focus);
                            it += 2;
                        } else if (candidate.cost <= budget && it%3==0) completeArc(candidate, cut, temp);
                        else proposeLink(candidate, cut, temp, unsigned(bits>>32));
                        continue;
                    }
                    const auto bits = word();
                    const int leftLength = std::max(1, int((bits & 255) * 24 >> 8) - 15);
                    const int count = std::min(8,batch-it);
                    const int span = n-leftLength-count+1;
                    const int radius = (bits & 0xff00) < 0x5500 ? span : std::min(span, 25-count);
                    const int gap = 1+int(((bits>>16)&65535)*radius >> 16);
                    const int l = int(((bits>>32)&65535)*(span-gap+1) >> 16);
                    int r=l+leftLength+gap;
                    if (bits>>63) {
                        for (int k=0;k<count;++k) refMoveBlock(candidate,l,l+leftLength,r+k,temp);
                    } else {
                        r+=count-1;
                        for (int k=0;k<count;++k) refMoveBlock(candidate,l+k,r-leftLength,r,temp);
                    }
                    it+=count-1;
                }
            }
            if (evolve) { offer(candidate); offer(refBest); }
        }
        // 收尾时枚举区间旋转 B C -> C B，及两端短块互换 B C D -> D C B。
        // 每个区间只统计一次窗口余量和最早后继；块内顺序不变。
        cushion=0.;
        const auto finish = stopSA + std::chrono::milliseconds(200);
        const int stride = n + 1;
        std::vector<long long> out(stride), pin(stride);
        std::vector<int> cross(stride * stride), leftSlack(n), rightSlack(n);
        std::vector<double> join(stride * stride);
        auto polish = [&]() {
            const auto& p = refBest.p;
            for (int i = 0; i < n; ++i) position[p[i]] = i;
            const double scale = std::max(1e-12, qsum + refBest.g);
            const double unit = scale / budget;
            for (int i = 0; i < n; ++i) {
                const int u = p[i];
                out[i + 1] = out[i] + a[u].out;
                pin[i + 1] = pin[i] + a[u].pin;
                leftSlack[i] = i + 1 - a[u].left;
                rightSlack[i] = a[u].right - i - 1;
                for (int j = 0; j < n; ++j)
                    join[(i + 1) * stride + j] = gain[u][p[j]] - 0.002 * scale * risk[u][p[j]];
            }
            // cross[mid,l] 是从 [l,mid) 出发、跨越 mid 的最早依赖终点。
            // 区间内部的依赖顺序不会变，不限制整个块的移动。
            std::fill(cross.begin(), cross.end(), n);
            for (const auto& [u, v] : edges) {
                int x = position[u], y = position[v];
                for (int cut = x + 1; cut <= y; ++cut) {
                    int& first = cross[cut * stride + x];
                    first = std::min(first, y);
                }
            }
            for (int cut = 1; cut < n; ++cut) {
                int* row = cross.data() + cut * stride;
                for (int x = cut - 2; x >= 0; --x) row[x] = std::min(row[x], row[x + 1]);
            }
            // 同一轮可选多个不相接的改动，至少隔一个固定节点，边界贡献才可相加。
            struct Choice { int l, mid, r, end; };
            std::vector<Choice> choice(stride + 1);
            std::vector<double> dp(stride + 1);
            for (int l = 0; l + 1 < n; ++l) {
                if ((l & 7) == 0 && Clock::now() >= finish) return false;
                dp[l + 1] = std::max(dp[l + 1], dp[l]);
                int bRight = n;
                const double* rowL = join.data() + l * stride;
                for (int mid = l + 1; mid < n; ++mid) {
                    const int limit = cross[mid * stride + l];
                    bRight = std::min(bRight, rightSlack[mid - 1]);
                    if (!bRight) break;
                    const long long bOut = out[mid] - out[l], bPin = pin[mid] - pin[l];
                    const double* rowM = join.data() + mid * stride;
                    const double partial = dp[l] - rowL[l] - rowM[mid];
                    int cLeft = n, cRight = n;
                    for (int r = mid + 1; r <= std::min(limit, mid + bRight); ++r) {
                        cLeft = std::min(cLeft, leftSlack[r - 1]);
                        cRight = std::min(cRight, rightSlack[r - 1]);
                        const long long cOut = out[r] - out[mid], cPin = pin[r] - pin[mid];
                        const long long bc = cOut * bPin - bOut * cPin;
                        const double* rowR = join.data() + r * stride;
                        const double base = partial - rowR[r] + rowR[l] - unit * bc;
                        if (cLeft >= mid - l && refBest.cost + bc <= budget) {
                            const double value = base + rowL[mid] + rowM[r];
                            if (value > dp[r + 1] + 1e-9) {
                                dp[r + 1] = value;
                                choice[r + 1] = {l, mid, r, r};
                            }
                        }
                        if (mid - l > 6) {
                            if (cLeft < mid - l) break;
                            continue;
                        }
                        const int maxEnd = std::min({limit, cross[r * stride + mid], mid + bRight, r + 6, r + mid - l + cRight});
                        for (int t = r + 1; t <= maxEnd; ++t) {
                            if (leftSlack[t - 1] < r - l) break;
                            if (mid - l - (t - r) > cLeft) continue;
                            const long long extra = (out[t] - out[r]) * (bPin + cPin)
                                - (pin[t] - pin[r]) * (bOut + cOut);
                            if (refBest.cost + bc + extra > budget) continue;
                            const double* rowT = join.data() + t * stride;
                            const double value = base + rowL[r] + rowM[t] + rowT[mid] - rowT[t] - unit * extra;
                            if (value > dp[t + 1] + 1e-9) {
                                dp[t + 1] = value;
                                choice[t + 1] = {l, mid, r, t};
                            }
                        }
                    }
                }
            }
            for (int i = n; i <= n + 1; ++i) dp[i] = std::max(dp[i], dp[i - 1]);
            if (dp[n + 1] <= 1e-9) return false;
            std::vector<int> trial = p;
            for (int at = n + 1; at > 0; ) {
                if (dp[at] <= dp[at - 1]) { --at; continue; }
                const auto [l, mid, r, t] = choice[at];
                auto dest = trial.begin() + l;
                dest = std::copy(p.begin() + r, p.begin() + t, dest);
                dest = std::copy(p.begin() + mid, p.begin() + r, dest);
                std::copy(p.begin() + l, p.begin() + mid, dest);
                at = l;
            }
            auto improved = evaluate(trial);
            if (improved.cost > budget || improved.f <= refBest.f + 1e-12) return false;
            refRecord(improved);
            return true;
        };
        while (refBest.cost <= budget && Clock::now() < finish && polish()) {}

        const bool flow = n >= 64 && m <= n && (dense > 8*n || !active) && !anchors && refBest.cost < budget*.98
            && std::count_if(a.begin(), a.end(), [&](const Agent& x) { return x.right-x.left < n*.65; }) <= n/3;
        // 自由排序时最省钱的顺序按 out / pin 递增。把 u→v 合成一块，计算强制相邻的最低额外成本。
        std::vector<double> joinPrice;
        if (openGraph || flow) {
            std::vector<int> sorted(n), rank(n);
            for (int i = 0; i < n; ++i) sorted[i] = i;
            std::sort(sorted.begin(), sorted.end(), [&](int u, int v) {
                return a[u].out * a[v].pin < a[v].out * a[u].pin;
            });
            std::vector<long long> sumOut(n + 1), sumPin(n + 1);
            for (int i = 0; i < n; ++i) {
                int u = sorted[i];
                rank[u] = i;
                sumOut[i + 1] = sumOut[i] + a[u].out;
                sumPin[i + 1] = sumPin[i] + a[u].pin;
            }
            // 将 u 移到合并块的插入位置 k，前缀差给出与跨过的节点换序的成本。
            auto lift = [&](int u, int k) {
                return a[u].pin * (sumOut[k] - sumOut[rank[u]]) - a[u].out * (sumPin[k] - sumPin[rank[u]]);
            };
            joinPrice.resize(n * n);
            for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v) {
                const long long length = a[u].out + a[v].out, price = a[u].pin + a[v].pin;
                int k = std::lower_bound(sorted.begin(), sorted.end(), length, [&](int w, long long total) {
                    return a[w].out * price < total * a[w].pin;
                }) - sorted.begin();
                const auto extra = std::max(0LL, a[u].out * a[v].pin - a[v].out * a[u].pin);
                joinPrice[u * n + v] = (lift(u, k) + lift(v, k) + extra) * invBudget;
            }
        }
        // 以当前排列为参照，先找每个节点在可移动范围内的最低代价，再估计相邻时共同位置的损失。
        if (flow && !openGraph) {
            const auto& p=refBest.p;
            refresh(p,0,n);
            std::vector<int> lo(n),hi(n);
            std::vector<long long> floor(n), shift(n*(n+1));
            for(int u=0;u<n;++u) {
                lo[u]=a[u].left-1;
                hi[u]=a[u].right;
                for(int v:prev[u]) lo[u]=std::max(lo[u],position[v]+1);
                for(int v:next[u]) hi[u]=std::min(hi[u],position[v]);
                floor[u]=std::numeric_limits<long long>::max();
                for(int t=lo[u];t<=hi[u];++t) {
                    long long c=a[u].pin*gaps[t].out-a[u].out*gaps[t].pin;
                    shift[u*(n+1)+t]=c;
                    floor[u]=std::min(floor[u],c);
                }
            }
            for(int i=0;i<n;++i) for(int j=0;j<i;++j) {
                long long c=std::numeric_limits<long long>::max();
                int first=std::max(lo[i],lo[j]),last=std::min(hi[i],hi[j]);
                for(int t=first;t<=last;++t)
                    c=std::min(c,shift[i*(n+1)+t]+shift[j*(n+1)+t]);
                double v=first>last ? 100./std::max(1.,qsum+refBest.g) : (c-floor[i]-floor[j])*invBudget;
                joinPrice[i*n+j]=joinPrice[j*n+i]=v;
            }
        }
        // 拍卖法近似求解相邻边的指派松弛。保留对偶行价，估计换掉一条边后空出的末端价值。
        std::vector<double> potential(n+1), row(n+1), col(n+1);
        auto auction = [&]() {
            const int k = n + 1;
            const double scale = std::max(1., qsum + refBest.g);
            std::vector<double> price(k), profit(k * k);
            for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j)
                profit[i*k+j] = gain[i][j] - scale * (.002 * risk[i][j] + 4 * joinPrice[i*n+j]);
            for (int i = 0; i < k; ++i) profit[i*k+i] = -1e30;
            std::vector<int> dest(k), owner(k), color(k), path;
            int bids = 0;
            for (double eps : {2., .5, .125}) {
                std::fill(owner.begin(), owner.end(), -1);
                for (int i = 0; i < k; ++i) {
                    int x = i;
                    while (x >= 0) {
                        if (++bids > 100000) return;
                        int t = -1;
                        double hi = -1e60, lo = -1e60;
                        for (int j = 0; j < k; ++j) {
                            double val = profit[x*k+j] - price[j];
                            if (val > hi) lo = hi, hi = val, t = j;
                            else if (val > lo) lo = val;
                        }
                        price[t] += hi - lo + eps;
                        potential[x] = hi;
                        dest[x] = t;
                        std::swap(x,owner[t]);
                    }
                }
            }
            col = price;
            for (int i = 0; i < k; ++i) row[i] = profit[i*k+dest[i]] - price[dest[i]];
            if (!openGraph) return;
            // 每次合并使指派净收益损失最少的两个环；虚拟节点同时标记起点和终点。
            for (;;) {
                std::fill(color.begin(), color.end(), -1);
                int count = 0;
                for (int i = 0; i < k; ++i) if (color[i] < 0) {
                    for (int j = i; color[j] < 0; j = dest[j]) color[j] = count;
                    ++count;
                }
                if (count == 1) break;
                int x = 0, y = 0;
                double best = -1e90;
                for (int i = 0; i < k; ++i) for (int j = 0; j < i; ++j) if (color[i] != color[j]) {
                    double val = profit[i*k+dest[j]] + profit[j*k+dest[i]]
                               - profit[i*k+dest[i]] - profit[j*k+dest[j]];
                    if (val > best) best = val, x = i, y = j;
                }
                std::swap(dest[x],dest[y]);
            }
            for (int i = dest[n]; i != n; i = dest[i]) path.push_back(i);
            refRecord(evaluate(path));
        };
        if (openGraph || flow) auction();

        const bool canChain=flow && n>=128 && m*8<=n;
        // 以多个不相交的后继轮换构造一次重接。单个偶环会拆开原路径，先保留它，等另一环接回。
        if (flow) {
            const auto pairEnd = std::min(deadline - std::chrono::milliseconds(useSeam ? seamSlice : 0), start + std::chrono::milliseconds(canChain ? 890 : openGraph ? 3400 : light ? 3330 : 3830));
            constexpr int K = 9, F = 11;
            struct Ring { int v[K], len; double w, key; };
            std::vector<Ring> loops[K+1];
            const int k = n+1;
            std::vector<int> dest(k), after(k), path(n), id(k), deg(k);
            std::vector<unsigned char> used(k);
            std::vector<std::array<int,F>> lists(k);
            std::vector<double> w(k*k), key(k*k), dual(k);
            int sorted[2*K], order[2*K];
            RefCandidate walk = refBest, candidate;
            for (int sweep=0; Clock::now()<pairEnd; ++sweep) {
                if (sweep%20==0) walk=refBest;
                const auto& p = walk.p;
                const double scale=std::max(1.,qsum+walk.g);
                const double unit=scale*invBudget;
                const double penalty=draw(5) ? draw(8)*(openGraph?1.2:.26) : 0.;
                const double factor=draw(4) ? .25+.18*draw(5) : 0.;
                const int span=std::min(n,16+draw(1<<(5+draw(4))));
                const int L=draw(9)?draw(n-span+1):draw(2)?0:n-span, R=L+span;
                refresh(p,0,n);
                auto arc=[&](int x,int y) {
                    return !x || y==n ? 0. : gain[p[x-1]][p[y]]-.002*scale*risk[p[x-1]][p[y]];
                };
                auto tax=[&](int x,int y) {
                    return !x || y==n ? 0. : penalty*scale*joinPrice[p[x-1]*n+p[y]];
                };
                for (int x=L; x<=R; ++x) {
                    int u=x?p[x-1]:n, v=x<n?p[x]:n;
                    double price=(row[u]-col[v])*factor;
                    dual[x]=.5*(arc(x,x)-tax(x,x)-price);
                }
                const double distance[]={.0,.02,.06,.15,.32};
                const double slope=distance[draw(5)];
                for (int x=L; x<=R; ++x) {
                    double d0=arc(x,x), t0=tax(x,x);
                    int zc=0;
                    for (int y=L;y<=R;++y) {

                        double z=arc(x,y)-d0;
                        w[x*k+y]=z;
                        double rank=z+t0-tax(x,y)+dual[x]-dual[y]-slope*std::abs(x-y);
                        if (x==y || x==y+1 || (x && y<n && forbidden[p[x-1]*n+p[y]]))
                            rank=-1e60;
                        key[x*k+y]=rank;
                        if (rank>-55.) id[zc++]=y;
                    }
                    deg[x]=std::min(F,zc);
                    std::partial_sort(id.begin(),id.begin()+deg[x],id.begin()+zc,
                        [&](int a,int b) {return key[x*k+a]>key[x*k+b];});
                    std::copy_n(id.begin(),deg[x],lists[x].begin());
                }
                const double warm=sweep%20<6 ? 2.+draw(4)*2. : 0.;
                double best=-warm;
                int updated=0;
                auto joinRings=[&](const Ring& a1,const Ring& b1) {
                    int len=0;
                    double sum=a1.w+b1.w;
                    if (sum<best-40.) return;
                    for (const Ring* c : {&a1,&b1}) for (int i=0;i<c->len;++i) {
                        int x=c->v[i], j=len++;
                        while(j && sorted[j-1]>x) sorted[j]=sorted[j-1],--j;
                        if (j && sorted[j-1]==x) return;
                        sorted[j]=x;
                        dest[x]=c->v[i+1==c->len?0:i+1];
                    }
                    for(int i=1;i<len;++i) after[sorted[i-1]]=sorted[i];
                    int x=sorted[0], pos=x;
                    long long context=gaps[x].out, dc=0;
                    for (int i=0;i<len-1;++i) {
                        int l=dest[x];
                        if (l==sorted[len-1]) return;
                        order[i]=l;
                        x=after[l];
                        if (!openGraph && (a[p[l]].left>pos+1 || a[p[l]].right<=pos)) return;
                        dc+=(context-gaps[l].out)*(gaps[x].pin-gaps[l].pin);
                        context+=gaps[x].out-gaps[l].out;
                        pos+=x-l;
                    }
                    if (walk.cost+dc>budget || sum-unit*dc<=best+1e-7) return;
                    path=p;
                    auto out=path.begin()+sorted[0];
                    for (int i=0;i<len-1;++i)
                        out=std::copy(p.begin()+order[i],p.begin()+after[order[i]],out);
                    if (!openGraph) {
                        for (int i=sorted[0];i<sorted[len-1];++i)
                            if (a[path[i]].left>i+1 || a[path[i]].right<=i) return;
                    }
                    auto cur=evaluate(path);
                    double real=(cur.f-walk.f)*scale;
                    if (real<=best+1e-7 || cur.cost>budget) return;
                    for (auto [u,v]:edges) if (position[u]>=position[v]) return;
                    best=real;
                    updated=b1.len ? 2 : 1;
                    candidate=std::move(cur);
                };
                const int depth=5+draw(5);
                const double slack=7.+draw(9)*3.;
                int visits=0;
                Ring t{};
                for (auto& group:loops) group.clear();
                auto extend=[&](auto&& self,int len,double score,double rank)->void {
                    int x=t.v[len-1], y=t.v[0];
                    if (len>=2) {
                        t.key=rank+key[x*k+y];
                        t.w=score+w[x*k+y];
                        t.len=len;
                        if (t.key>-slack && t.w>-37.) {
                            loops[len].push_back(t);
                            if (len&1) joinRings(t,Ring{});
                        }
                    }
                    if (len>=depth || len>=K || ++visits>32000) return;
                    int cap=std::min(deg[x],len<3 ? F : len<5 ? 5 : 3);
                    for (int j=0;j<cap;++j) {
                        int z=lists[x][j];
                        if (z<=y || used[z]) continue;
                        double add=rank+key[x*k+z];
                        if (add < -slack) break;
                        t.v[len]=z; used[z]=1;
                        self(self,len+1,score+w[x*k+z],add);
                        used[z]=0;
                    }
                };
                for (int x=L;x<R;++x) {
                    t.v[0]=x; extend(extend,1,0.,0.);
                    if (visits>32000 || best>5.) break;
                }
                int count=15+draw(28);
                for (auto& group : loops) if (int(group.size())>count) {
                    std::nth_element(group.begin(),group.begin()+count,group.end(),
                        [](const Ring& u,const Ring& v) { return u.key>v.key; });
                    group.resize(count);
                }
                for(int i=2;i<=depth;++i) for(int j=i;j<=depth;j+=2)
                    for (const auto& x : loops[i]) for (const auto& y : loops[j]) {
                        if (i==j && x.v[0]>=y.v[0]) continue;
                        if (x.key+y.key<best-slack) continue;
                        joinRings(x,y);
                    }
                if (updated && candidate.f>refBest.f-35./scale) {
                    walk=std::move(candidate);
                    refRecord(walk);
                }
            }
        }
        // 沿一条暂缺的后继边连续增广。每步补两条高价值边，剩余缺口留给下一层。
        if (canChain) {
            const bool road=std::all_of(rawWindow.begin(),rawWindow.end(),[&](auto& v){return v.left==1 && v.right==n;});
            const auto until=std::min(deadline-std::chrono::milliseconds(useSeam?(openGraph?1530:road?530:seamSlice):0),
                                      start+std::chrono::milliseconds(4460));
            constexpr int F=18;
            const int k=n+1;
            const double scale=std::max(1.,qsum+refBest.g), unit=scale*invBudget;
            std::vector<float> merit(k*k),weight(k);
            std::vector<std::array<int,F>> best(4*k);
            std::vector<int> keys(k),pos(k);
            for(int u=0;u<k;++u) for(int v=0;v<k;++v) {
                double g=u==n || v==n ? 0. : gain[u][v]-.002*scale*risk[u][v];
                merit[u*k+v]=g-row[u]-col[v];
            }
            for(int t=0;t<4;++t) {
                for(int x=0;x<k;++x) {
                    for(int y=0;y<k;++y) {
                        int u=(t&1)?y:x, v=(t&1)?x:y;
                        double fee=(t<2 || u==n || v==n)?0.:4.*scale*joinPrice[u*n+v];
                        weight[y]=u==v ? -1e9 : merit[u*k+v]-fee;
                        keys[y]=y;
                    }
                    std::partial_sort(keys.begin(),keys.begin()+F,keys.end(),
                                      [&](int i,int j){return weight[i]>weight[j];});
                    std::copy_n(keys.begin(),F,best[t*k+x].begin());
                }
            }
            struct Path { std::vector<int> p; double score; long long cost; int gap,level; };
            struct Step {
                int id,l,m,r,gap;
                long long cost;
                double score,key;
                bool operator<(const Step& s)const {return key>s.key;}
            };
            std::vector<Path> front(221);
            std::vector<Step> next,bank;

            using Mask=unsigned long long;
            std::vector<Mask> srcBit(k),dstBit(k),low(k),high(k);
            for(int i=0;i<m;++i) {
                auto [u,v]=edges[i];srcBit[u]|=1ULL<<i;dstBit[v]|=1ULL<<i;
            }

            std::vector<double> mark(k*k); std::vector<int> seen(k*k,-1);
            RefCandidate current=refBest;
            int stale=0;
            int cooldown=0,hops=0;
            std::vector<std::pair<int,float>> locked;
            std::vector<unsigned char> masked(k*k);
            for (int turn=0;Clock::now()<until;++turn) {
                bool rev=turn&1;
                int cap=3+draw(11),depth=8+draw(14),fan=5+draw(8);
                double delay=.86+.03*draw(6);
                double rent=draw(4)?1.:.45+draw(12)*.14;
                auto& p=current.p;
                auto end=[&](const auto& p,int i){return i==n?n:p[i];};
                auto src=[&](const auto& p,int i){return i?p[i-1]:n;};
                auto edge=[&](int x,int y){return rev ? merit[y*k+x] : merit[x*k+y];};
                bool kick=road && stale>=19;
                if (!road) current=refBest;
                else if(kick) {
                    if (current.f<refBest.f-100./scale || ++hops==9) current=refBest,hops=0;
                    int take=1+draw(4);
                    for(int i=0;i<take;++i) {
                        int id=0;
                        double low=1e30;
                        for (int j=0;j<4;++j) {
                            int c=draw(k),x=src(p,c),y=end(p,c);
                            double score=merit[x*k+y]-(x==n || y==n?0.:2.*scale*joinPrice[x*n+y]);
                            if (score<low) low=score,id=x*k+y;
                        }
                        if (masked[id]) continue;
                        locked.push_back({id,merit[id]});
                        masked[id]=1;
                        merit[id]-=52;
                    }
                    cooldown=8+draw(8);
                    stale=0;
                }
                double before=refBest.f;
                int visits=std::min(220,cap*depth);
                cap=4;
                bank.clear();
                double diversify=.09*draw(6);
                front[0].p=p;front[0].score=0.;front[0].cost=current.cost;front[0].level=0;
                long long frontRoot=current.cost;
                if(rev) std::reverse(front[0].p.begin(),front[0].p.end());
                const auto& q=front[0].p;
                int root=draw(k);
                if (!locked.empty()) {
                    int u=locked[draw(locked.size())].first;
                    root=std::find(q.begin(),q.end(),rev?u/k:u%k)-q.begin();
                } else for (int i=0;i<4;++i) {
                    int z=draw(k);
                    if (edge(src(q,z),end(q,z))<edge(src(q,root),end(q,root))) root=z;
                }
                front[0].gap=root;
                double peak=0.;
                int origin=src(q,root)*k+end(q,root);
                mark[origin]=-delay*edge(src(q,root),end(q,root)); seen[origin]=turn;
                bool pivot=draw(5);
                auto better=[](const auto& a,const auto& b){return a.key<b.key;};
                for(int id=0;id<visits;++id) {
                    next.clear();
                    int offset=k*(rev+2*draw(2));
                    {
                        const auto& s=front[id];
                        const auto& a1=s.p;
                        int x=s.gap, from=src(a1,x),to=end(a1,x);
                        struct Spot {
                            int u,v;
                            long long o,p;
                            float lost;
                        };
                        Spot points[501];
                        long long out=0,pin=0;
                        for(int i=0;i<n;++i){
                            int v=a1[i],u=src(a1,i);
                            pos[v]=i;
                            points[i]={u,v,out,pin,edge(u,v)};
                            out+=rev?a[v].pin:a[v].out;
                            pin+=rev?a[v].out:a[v].pin;
                            if(road && !openGraph) {
                                low[i+1]=low[i]^srcBit[v];
                                high[i+1]=high[i]^dstBit[v];
                            }
                        }
                        pos[n]=n;
                        points[n]={a1[n-1],n,out,pin,edge(a1[n-1],n)};
                        const auto& A=points[x];
                        int bw=offset+(rev?-k:k);
                        int left[F],right[F];
                        auto before=[&](int u){return u==n?0:pos[u]+1;};
                        for(int j=0;j<fan;++j) {
                            left[j]=pos[best[offset+from][j]];
                            right[j]=before(best[bw+to][j]);
                        }
                        auto bridge=[&](int y,int z) __attribute__((always_inline)) {
                            int l,m,r;
                            if(x<y && y<z) l=x,m=y,r=z;
                            else if(y<z && z<x) l=y,m=z,r=x;
                            else if(z<x && x<y) l=z,m=x,r=y;
                            else return;
                            const auto& B=points[y];
                            const auto& C=points[z];
                            long long dc=(C.o-A.o)*(B.p-A.p)-(B.o-A.o)*(C.p-A.p);
                            double t0=edge(from,B.v),t1=edge(B.u,C.v),t2=edge(C.u,to);
                            double weak=pivot?std::min({t0,t1,t2}):t2;
                            double score=s.score+t0+t1+t2-A.lost-B.lost-C.lost-unit*dc;
                            double key=score-delay*weak-unit*(rent-1.)*(s.cost+dc-frontRoot);
                            if (int(next.size())==cap && key<=next.front().key && score<=peak+1e-6) return;
                            if (road && !openGraph && (rev?((high[m]^high[l])&(low[r]^low[m])):((low[m]^low[l])&(high[r]^high[m])))) return;
                            int j=weak==t2?z:weak==t1?y:x, open=weak==t2?C.u*k+to:weak==t1?B.u*k+C.v:from*k+B.v;
                            int slot=j==m?r:j==l?l:l+r-m;
                            long long cost=s.cost+dc;
                            if (cost<=budget && score>peak+1.e-6) {
                                    auto order=a1;
                                    std::rotate(order.begin()+l,order.begin()+m,order.begin()+r);
                                    if (rev) std::reverse(order.begin(),order.end());
                                    auto trial=evaluate(order);
                                    bool ok=trial.cost<=budget;
                                    if (!openGraph) {
                                        for (int u=0;u<n && ok;++u)
                                            ok=a[u].left<=position[u]+1 && a[u].right>position[u];
                                        for (auto [u,v]:edges) if (position[u]>=position[v]) {ok=false; break;}
                                    }
                                    if (ok) peak=score,refRecord(trial),current=std::move(trial);
                                }
                                if ((seen[open]==turn && key<=mark[open]+1.e-6) || (int(next.size())==cap && key<=next.front().key)) return;
                                seen[open]=turn; mark[open]=key;
                                if (int(next.size())==cap) {
                                    std::pop_heap(next.begin(),next.end());next.pop_back();
                                }
                                next.push_back({id,l,m,r,slot,cost,score,key});
                                std::push_heap(next.begin(),next.end());
                        };
                        for(int b=0;b<fan;++b) {
                            int y=left[b],z=right[b];
                            if (y!=x) {
                                int u=points[y].u;
                                for(int c=0;c<fan;++c) bridge(y,pos[best[offset+u][c]]);
                                for(int c=0;c<fan;++c) bridge(y,right[c]);
                                for(int t=1;t<=2;++t) {
                                    if(x>=t) bridge(y,x-t);
                                    if(y+t<=n) bridge(y,y+t);
                                }
                            }
                            if (z!=x && pivot) {
                                int v=points[z].v;
                                for(int c=0;c<fan;++c) bridge(before(best[bw+v][c]),z);
                                for(int t=1;t<=2;++t) {
                                    if(z>=t) bridge(z-t,z);
                                    if(x+t<=n) bridge(x+t,z);
                                }
                            }
                        }
                    }
                    if (peak>4. || Clock::now()>=until) break;
                    int level=front[id].level+1;
                    if(level<2*depth) for(auto move:next) {
                        move.key-=diversify*level;
                        bank.push_back(move);
                        std::push_heap(bank.begin(),bank.end(),better);
                    }
                    if(bank.empty()) break;
                    std::pop_heap(bank.begin(),bank.end(),better);
                    auto c=bank.back();bank.pop_back();
                    auto& x=front[id+1];
                    x.p=front[c.id].p;x.level=front[c.id].level+1;
                    x.score=c.score;x.cost=c.cost;x.gap=c.gap;
                    std::rotate(x.p.begin()+c.l,x.p.begin()+c.m,x.p.begin()+c.r);
                }
                if (before<refBest.f-1.e-12) stale=hops=0;
                else if(!cooldown) ++stale;
                if(cooldown && --cooldown==0) {
                    for(auto [id,v]:locked) merit[id]=v,masked[id]=0;
                    locked.clear();
                }
            }
        }

        // 普通密集图把末段交给接力束；固定点较多或强连接较少时保留片段重排。
        bool extendSeam=false;
        if (useSeam && useBand && !anchors && n>200) {
            int rich=0;
            for(int i=0;i<16*n;++i) rich+=arcs[i].gain>45;
            extendSeam=rich>=4*n;
        }
        if(extendSeam || (!anchors && refBest.cost<.99*budget)) deadline=bandEnd;
        if (useSeam && refBest.cost <= budget && Clock::now()<deadline)
        // 每次旋转后暂不计一条新边的全部损失，下一层优先重接它。
        // 单点搬移可临时推开极少数窗口边界成员，下一步必须用反向单点搬移覆盖整个越窗区间。
        // 欠位编码为 ±(首端位置+1+512*末端位置)，正号表示须右移。全程保持 DAG 和预算。
        {
            const int pitch=n+1;
            double scale=std::max(1.,qsum+refBest.g);
            std::vector<float> val(pitch*pitch,(refBest.g-.002*scale*refBest.e)/(n-1));
            for(int u=0;u<n;++u) for(int v=0;v<n;++v)
                val[u*pitch+v]=gain[u][v]-.002*scale*risk[u][v];
            // 端点价格在任一排列中只出现一次，扣除后比较真正容易替换的边。
            std::vector<float> sell(pitch,-1.e6),buy(pitch,-1.e6);
            for(int u=0;u<=n;++u) for(int v=0;v<=n;++v) if (u!=v) {
                if (u<n && v<n && (a[u].left>=a[v].right || a[u].right+1<a[v].left || forbidden[u*n+v])) continue;
                sell[u]=std::max(sell[u],val[u*pitch+v]);
                buy[v]=std::max(buy[v],val[u*pitch+v]);
            }
            for(int u=0;u<=n;++u) for(int v=0;v<=n;++v)
                val[u*pitch+v]-=.46f*(sell[u]+buy[v]);
            auto tip=[&](const auto& p,int j){return j==n?n:p[j];};
            auto src=[&](const auto& p,int j){return j?p[j-1]:n;};
            auto edge=[&](const auto& p,int j){return val[src(p,j)*pitch+tip(p,j)];};
            struct State {
                std::vector<unsigned short> p;
                std::array<short,502> place;
                long long cost;
                double score;
                int slot,scar,debt=0;
            };
            struct Branch {
                double key,score;
                long long cost;
                int from,l,m,r,slot,extra=0,debt=0;
                bool operator<(const Branch& x) const {return key>x.key;}
            };
            struct Cut {
                long long out,pin;
                int u,v;
                short forward,back;
                float lost;
            };
            auto exchange=[](auto& p,int l,int r,int d,int k) {
                auto a=p.begin()+l, b=p.begin()+r;
                if (d==k) std::swap_ranges(a,a+d,b);
                else {
                    std::rotate(a,b,b+k);
                    std::rotate(a+k,a+k+d,b+k);
                }
            };
            struct Near {
                unsigned short v[4];
                int extra;
            };
            // 已由窗口强制的弧，或存在替代路径的弧，不会额外禁止任何可行旋转。
            std::vector<std::vector<int>> outArc(n),inArc(n);
            for(auto [u,v]:edges) if(a[u].right+int(across)>a[v].left && !forbidden[u*n+v]) {
                outArc[u].push_back(v);
                inArc[v].push_back(u);
            }
            std::vector<Near> succ(n),pred(n);
            for(int i=0;i<n;++i) {
                auto pack=[&](Near& b,const std::vector<int>& a,int none) {
                    b.extra=int(a.size())-4;
                    for(int k=0;k<4;++k) b.v[k]=k<int(a.size()) ? a[k] : none;
                };
                pack(succ[i],outArc[i],n);
                pack(pred[i],inArc[i],n+1);
            }
            struct Bill { long long out,pin; int left,right; };
            std::vector<Bill> bills(n);
            for(int u=0;u<n;++u) bills[u]={a[u].out,a[u].pin,a[u].left,a[u].right};
            std::vector<Cut> cells(n+7);
            auto *w=cells.data()+3;
            std::vector<unsigned char> touched(2*pitch*pitch,255);
            std::vector<double> height(2*pitch*pitch);
            std::vector<State> front(90),layer(90);
            std::vector<Branch> heap,pending;
            RefCandidate route=refBest;
            int shaky=0;
            for(int i=1;i<n;++i) shaky+=edge(refBest.p,i)<-35;
            const bool rough=sparseMode || across || shaky*8>=n;
            // 以附近可接边的典型落差为单位，同时缩放净边值和 token 代价。
            std::vector<float> sizes;
            for(int i=0;i<n;++i) {
                int u=refBest.p[i];
                float rank[125];
                int k=0;
                for(int j=std::max(0,i-59);j<std::min(n,i+62);++j) {
                    int v=refBest.p[j];
                    if(i==j || i+1==j || a[u].left>=a[v].right || a[u].right+1<a[v].left || forbidden[u*n+v])continue;
                    rank[k++]=-val[u*pitch+v];
                }
                if(k>=5+1){
                    std::nth_element(rank,rank+5,rank+k);
                    sizes.push_back(rank[5]-*std::min_element(rank,rank+5));
                }
            }
            if(rough && !disconnected && int(sizes.size())>n/3){
                int at=sizes.size()/2;
                std::nth_element(sizes.begin(),sizes.begin()+at,sizes.end());
                double factor=std::clamp(std::pow(16/std::max(1.,double(sizes[at])),85*.01),30*.01,220*.01);
                for(float& x:val)x*=factor;
                scale*=factor;
            }
            auto clean=val;
            auto normal=val;
            auto updateMarks=[&](){
                int where[500];
                const auto& path=refBest.p;
                for(int i=0;i<n;++i) where[path[i]]=i;
                if(!rough || disconnected) return;
                float mark[501]={},ask[501]={},bid[501]={},fwd[501],rev[501];
                int l[501],r[501];
                long long O[501]={},P[501]={};
                float avg=0;
                for(int i=0;i<n;++i) {
                    int u=path[i];
                    O[i+1]=O[i]+a[u].out;P[i+1]=P[i]+a[u].pin;
                    l[u]=a[u].left-1;r[u]=a[u].right-1;
                    for(int v:prev[u]) l[u]=std::max(l[u],where[v]+1);
                    for(int v:next[u]) r[u]=std::min(r[u],where[v]-1);
                    float d=std::min(i-l[u],r[u]-i)+(r[u]-l[u])*.25f;
                    mark[u]=22*5/(5+d);avg+=mark[u];
                }
                avg/=n;
                for(int u=0;u<n;++u) mark[u]-=avg;
                auto penalty=[&](int u,int i,int j) {
                    int t=j+(j>i);
                    auto dc=(O[t]-O[i])*a[u].pin-(P[t]-P[i])*a[u].out;
                    int dx=std::max({0,l[u]-j,j-r[u]});
                    return float(dc*scale*invBudget*.01*52+4*dx);
                };
                for(int step=0;step<2;++step) {
                    const float cap=30;
                    for(int i=0;i<n;++i) {
                        int u=path[i];
                        fwd[u]=rev[u]=-cap;
                        ask[u]=std::clamp(ask[u],-cap,cap);
                        bid[u]=std::clamp(bid[u],-cap,cap);
                    }
                    for(int i=0;i<n;++i) {
                        int u=path[i];
                        float oldx=normal[u*pitch+tip(path,i+1)];
                        for(int j=std::max(0,i-95);j<=std::min(n-1,i+95);++j) {
                            int v=path[j];
                            if(i==j || j==i+1 || l[u]>=r[v] || r[u]+1<l[v] || forbidden[u*n+v]) continue;
                            float f=normal[u*pitch+v]-.01f*22*std::abs(j-i-1);
                            if(f<-3*cap) continue;
                            float charge=std::min(penalty(u,i,j-(j>i)),penalty(v,j,i+(j>i)));
                            f-=std::clamp(charge,-cap,cap);
                            float oldy=normal[src(path,j)*pitch+v];
                            fwd[u]=std::max(fwd[u],f-.01f*60*oldy-bid[v]);
                            rev[v]=std::max(rev[v],f-.01f*60*oldx-ask[u]);
                        }
                    }
                    float mean=0;
                    for(int u=0;u<n;++u) {
                        ask[u]=std::min(fwd[u],cap);
                        bid[u]=std::min(rev[u],cap);
                        mean+=ask[u]+bid[u];
                    }
                    mean/=(2*n);
                    for(int u=0;u<n;++u) ask[u]-=mean,bid[u]-=mean;
                }
                for(int u=0;u<=n;++u) for(int v=0;v<=n;++v)
                    clean[u*pitch+v]=normal[u*pitch+v]+mark[u]+mark[v]-.01f*48*(ask[u]+bid[v]);
                val=clean;
            };
            updateMarks();
            int reset=0,plateau=0,idle=0;
            const auto atStart=Clock::now();
            for (int round=0;Clock::now()<deadline;++round) {
                const unsigned stamp=round%255;
                if(!stamp && round) std::fill(touched.begin(),touched.end(),255);
                if(!(round%240) || route.f < refBest.f-95./scale) route=refBest;
                if(round%240==0 || (reset && reset<=round)){
                    val=clean;
                    reset=0;
                }
                if(round && !(round%36) && !reset) updateMarks();
                if(plateau>=5 && round>=10){
                    plateau=0;
                    reset=round+15;
                    for(int i=0;i<10;++i){
                        int a=1+draw(n-1);
                        for(int h=0;h<22;++h){
                            int b=1+draw(n-1);
                            auto fee=[&](int x) {
                                int u=src(route.p,x)*pitch+tip(route.p,x);
                                return 2*clean[u]-val[u];
                            };
                            if(fee(b)<fee(a)) a=b;
                        }
                        val[src(route.p,a)*pitch+tip(route.p,a)]-=13.f;
                    }
                }
                ++plateau;
                int pct=100*(Clock::now()-atStart)/std::max(Clock::duration(1),deadline-atStart);
                int age=idle;
                if(route.f>=refBest.f-1.e-10 && !reset) ++idle;
                const bool gather=!disconnected && (rough ? (round<60 || (age<3 && pct<50)) : (round<32 || (age<4 && pct<35)));
                const bool sweep=disconnected || across || (!sparseMode && n>=350);
                const int startWidth=gather?5+draw(5):0+(sweep?31+draw(33):12+draw(28));
                const int repeat=gather?24+draw(24):(sweep?120+draw(125):62+draw(79));
                const double delay=1.-.005*draw(6);
                int root=1+draw(n-1);
                for(int i=0;i<(sweep?6:3);++i) {
                    int j=1+draw(n-1);
                    if(edge(route.p,j)<edge(route.p,root)) root=j;
                }

                int count=1;
                front[0].p.assign(route.p.begin(),route.p.end()); front[0].cost=route.cost; front[0].score=0.; front[0].slot=root;front[0].scar=-1;front[0].debt=0;
                for(int i=0;i<n;++i) front[0].place[route.p[i]]=i;
                front[0].place[n]=n;
                front[0].place[n+1]=-1;
                double peak=1.e-6;
                int original=src(route.p,root)*pitch+tip(route.p,root);
                touched[original]=stamp;
                height[original]=0.;
                for(int depth=0;depth<repeat && count && Clock::now()<deadline;++depth) {
                    int width=gather?std::min(90,startWidth+depth*4/20):
                        sweep?startWidth:std::min(90,startWidth+depth*8/10+std::min(plateau,22));
                    
                    heap.clear();pending.clear();
                    double cutoff=-1.e100;
                    const int freeSlot=depth%2;
                    for(int id=0;id<count;++id) {
                        const auto& s=front[id];
                        const auto& p=s.p;
                        const int slot=s.slot,hole=s.debt?s.slot:s.scar;
                        double dormant=hole<0?0.:std::min(0.,double(edge(p,hole)));
                        int L=std::max(slot-(sweep?34:26)-draw(sweep?42:36),0);
                        int R=std::min(slot+(sweep?34:26)+draw(sweep?42:36),n);
                        if(!freeSlot && !gather){
                            if(draw(2)) L=std::max(0,L-(sweep?138:108));
                            else R=std::min(n,R+(sweep?138:108));
                        }
                        int jam=(std::abs(s.debt)&511)-1,far=std::abs(s.debt)>>9;
                        if(s.debt) {L=std::max(0,jam-22);R=std::min(n,far+22+1);}
                        const auto& position=s.place;
                        // 通常以断口为前缀原点。补位时改用越窗区间左端，并扣除实际搬移块的偏移。
                        int center=s.debt?jam:slot;
                        long long sumO=0,sumP=0;
                        for(int i=center-1;i>=L;--i) {
                            int v=p[i],u=src(p,i);
                            sumO-=bills[v].out; sumP-=bills[v].pin;
                            w[i]={sumO,sumP,u*pitch,v,short(bills[v].right-i-1),short(i+1-bills[v].left),val[u*pitch+v]};
                        }
                        sumO=sumP=0;
                        for(int i=center;i<R;++i) {
                            int v=p[i],u=src(p,i);
                            w[i]={sumO,sumP,u*pitch,v,short(bills[v].right-i-1),short(i+1-bills[v].left),val[u*pitch+v]};
                            sumO+=bills[v].out; sumP+=bills[v].pin;
                        }
                        int rowEnd=src(p,R)*pitch, last=tip(p,R);
                        w[R]={sumO,sumP,rowEnd,last,short(n),short(n),val[rowEnd+last]};

                        auto accept=[&](int l,int m,int r,int focus,int weak,double key,double score,long long dc,int debt) __attribute__((noinline)) {
                            touched[weak]=stamp; height[weak]=score;
                            if(debt) {
                                if((int)pending.size()==5) {
                                    if(key<=pending.front().key) return;
                                    std::pop_heap(pending.begin(),pending.end());
                                    pending.pop_back();
                                }
                                pending.push_back({key,score,s.cost+dc,id,l,m,r,focus,0,debt});
                                std::push_heap(pending.begin(),pending.end());
                                return;
                            }
                            if(score>peak) {
                                peak=score;
                                std::vector<int> order(p.begin(),p.end());
                                std::rotate(order.begin()+l,order.begin()+m,order.begin()+r);
                                plateau=0;route=evaluate(order); if(route.f>refBest.f+1.e-12) idle=0;
                                refRecord(route);

                            }
                            if((int)heap.size()==width) {
                                if(key<=heap[0].key) return;
                                std::pop_heap(heap.begin(),heap.end());
                                heap.pop_back();
                            }
                            heap.push_back({key,score,s.cost+dc,id,l,m,r,focus,0,debt});
                            std::push_heap(heap.begin(),heap.end());
                            if((int)heap.size()==width) cutoff=heap[0].key;
                        };
                        // 断点两侧各取一个短块。只需检查被换走的节点，中间可能有固定位置。
                        auto slip=[&](int l,int r,int d,int extra=0) {
                            int k=extra?extra:d;

                            auto& x=w[l]; auto& y=w[l+d]; auto& z=w[r]; auto& a1=w[r+k];
                            long long dc=(a1.out-y.out)*(z.pin-x.pin)-(a1.pin-y.pin)*(z.out-x.out);
                            if(s.cost+dc>budget) return;
                            const float t0=val[x.u+z.v],t1=val[a1.u+y.v],t2=val[z.u+x.v],t3=val[y.u+a1.v];
                            double sum=double(t0)+t1+t2+t3;
                            float first=std::min(t0,t1),other=std::min(t2,t3);
                            double low=std::min(first,other);
                            double second=std::min(std::max(first,other),std::min(std::max(t0,t1),std::max(t2,t3)));
                            double score=s.score+sum-x.lost-y.lost-z.lost-a1.lost-dc*scale*invBudget;
                            if(hole!=l && hole!=l+d && hole!=r && hole!=r+k) second=std::min(dormant,second);
                            double key=score-delay*low+.04*(sum-4*low)-0.5*std::min(0.,second+20);
                            if(key<=cutoff && score<=peak) return;
                            int focus,weak;
                            if(t0==low) focus=l,weak=x.u+z.v;
                            else if(t1==low) focus=l+k,weak=a1.u+y.v;
                            else if(t2==low) focus=r+k-d,weak=z.u+x.v;
                            else focus=r+k,weak=y.u+a1.v;
                            if(touched[weak]==stamp && height[weak]>=score-1.e-6 && score<=peak) return;
                            for(int i=l;i<l+d;++i) {
                                if(extra && w[i].forward<r+k-l-d) return;
                                for(int v:next[p[i]]) if(unsigned(position[v]-l-d)<unsigned(r+k-l-d)) return;
                            }
                            for(int i=r;i<r+k;++i) {
                                if(extra && w[i].back<r-l) return;
                                for(int v:prev[p[i]]) if(unsigned(position[v]-l)<unsigned(r-l)) return;
                            }
                            if(k!=d) for(int i=l+d;i<r;++i)
                                if(w[i].forward<k-d || w[i].back<d-k) return;

                            if(score>peak) {
                                peak=score;
                                std::vector<int> order(p.begin(),p.end());
                                exchange(order,l,r,d,k);
                                plateau=0;route=evaluate(order); if(route.f>refBest.f+1.e-12) idle=0;
                                refRecord(route);

                            }
                            if((int)heap.size()==width) {
                                if(key<=heap[0].key) return;
                                std::pop_heap(heap.begin(),heap.end());
                                heap.pop_back();
                            }
                            touched[weak]=stamp; height[weak]=score;
                            heap.push_back({key,score,s.cost+dc,id,l,-d,r,focus,extra});
                            std::push_heap(heap.begin(),heap.end());
                            if((int)heap.size()==width) cutoff=heap[0].key;
                        };
                        if(!s.debt && (across || !(round%8))) {
                            // 固定断口旁的短块，只计算一次它能移动到的最远位置。
                            unsigned char events[502]={};
                            int lo=n,hi=0;
                            for(int t=0;t<6;++t) {
                                int d=t/2+1,offset=t%2?d:0,i=slot-offset;
                                if(i<L || i+d>R) continue;
                                int from=L,to=R-d;
                                for(int j=i;j<i+d;++j) {
                                    from=std::max(from,i-w[j].back);
                                    to=std::min(to,i+w[j].forward);
                                    for(int u:prev[p[j]]) if(position[u]<i)
                                        from=std::max(from,position[u]+1);
                                    for(int u:next[p[j]]) if(position[u]>=i+d)
                                        to=std::min(to,position[u]-d);
                                }
                                if(from+d>=i && i+d>=to) continue;
                                lo=std::min(lo,from+offset);
                                hi=std::max(hi,to+offset);
                                events[from+offset]|=1<<t;
                                events[to+offset+1]|=1<<t;
                            }
                            int active=0;
                            for(int j=lo;j<=hi;++j) {
                                active^=events[j];
                                int distance=std::abs(slot-j);
                                if(!active || distance<2) continue;
                                int mask=active & (distance>3 ? 63 : distance==3 ? 15 : 3);
                                auto bad=[&](int k) {return (j<slot?w[k].forward:w[k].back)<distance;};
                                mask&=~(bad(j)?21:bad(j+1)?20:bad(j+2)?16:0);
                                mask&=~(bad(j-1)?42:bad(j-2)?40:bad(j-3)?32:0);
                                int l=std::min(slot,j),r=std::max(slot,j);
                                for(;mask;mask&=mask-1) {
                                    int t=__builtin_ctz(unsigned(mask)),d=t/2+1,offset=t%2?d:0;
                                    slip(l-offset,r-offset,d);
                                }
                            }
                        }
                        if(!s.debt && hole>=L && hole<=R && dormant<-23 && std::abs(hole-slot)<=50 &&
                           id<28 && !((id+depth)%2)) {
                            constexpr int take=6;
                            struct Group {
                                int place[take],size=0;
                                double value[take];
                                void put(int p,double score) {
                                    if(size==take && score<=value[take-1]) return;
                                    int i=take-1;
                                    if(size<take) i=size++;
                                    for(;i && value[i-1]<score;--i) {
                                        place[i]=place[i-1];value[i]=value[i-1];
                                    }
                                    place[i]=p; value[i]=score;
                                }
                            };
                            auto pair=[&](int i,int other) {
                                Group out{};
                                int lo=std::max(L,i-32),hi=std::min(R,i+32);
                                auto test=[&](int j) __attribute__((always_inline)) {
                                    float incoming=val[w[i].u+w[j].v],outgoing=val[w[j].u+w[i].v];
                                    double score=double(incoming)+outgoing-w[j].lost;
                                    score-=.01*65*std::min(incoming,outgoing);
                                    out.put(j,score);
                                };
                                if(i>lo && w[i-1].back) for(int j=lo;j<i;++j)
                                    if(j!=other && w[j].forward) test(j);
                                if(i<hi && w[i].forward) for(int j=i+1;j<=hi;++j)
                                    if(j!=other && w[j-1].back) test(j);
                                return out;
                            };
                            auto x=pair(slot,hole), y=pair(hole,slot);
                            for(int i=0;i<x.size;++i) for(int j=0;j<y.size;++j) {
                                int l=std::min(slot,x.place[i]),r=std::max(slot,x.place[i]);
                                int m=std::min(hole,y.place[j]),h=std::max(hole,y.place[j]);
                                if(m<l) std::swap(m,l),std::swap(r,h);
                                if(l<m && m<r && r<h && w[l].forward>=h-m && w[r].back>=r-l) slip(l,r,m-l,h-r);
                            }
                        }
                        auto expand=[&](int a0,int b0,int bound,bool reverse=false,bool repair=false) __attribute__((always_inline)) {
                            int jump=b0-a0;
                            bool permit=across && jump==1 && !repair;
                            if(jump>(gather?7:sweep?14:12))
                                bound=reverse?std::max(bound,a0-(gather?7:sweep?14:12)):std::min(bound,b0+(gather?7:sweep?14:12));
                            int at=repair?(reverse?jam:far+1):(reverse?a0-1:b0+1),debt=0,blocked=0,first=0;
                            if(reverse?at<bound:at>bound) return;
                            const auto& x=w[a0]; const auto& y=w[b0];
                            const long long do1=y.out-x.out,dp1=y.pin-x.pin;
                            const double xy=val[x.u+y.v],base=s.score+xy-x.lost-y.lost;
                            const double unit=scale*invBudget;
                            double penalty=hole==a0 || hole==b0?0.:dormant;
                            // 按原序对相邻两个切口做双精度筛选；末尾不足两项时只接纳第一项。
                            using V=double __attribute__((vector_size(16)));
                            const V pivot={xy,xy};
                            const double penalty0=std::min(0.,penalty+20.);
                            const int step=reverse?-1:1;
                            const long long offset=repair?y.out*dp1-y.pin*do1:0;
                            auto clear=[&](int q) __attribute__((always_inline)) {
                                if(reverse ? w[q].forward>=jump : w[q-1].back>=jump) return true;
                                if(!permit || ++blocked>4) return false;
                                int h=reverse?q+1:q-2;
                                if(!debt) first=h;
                                debt=reverse?-(h+1+512*first):first+1+512*h;
                                return true;
                            };
                            for(;reverse?at>=bound:at<=bound;at+=step*2) {
                                if(!clear(at)) break;
                                int debt0=debt;
                                bool both=at!=bound && clear(at+step);
                                const auto& z0=w[at];
                                const auto& z1=w[both?at+step:at];
                                auto cost=[&](const Cut& z){return z.out*dp1-z.pin*do1-offset;};
                                long long dc0=cost(z0),dc1=cost(z1);
                                V yz={val[y.u+z0.v],val[y.u+z1.v]},zx={val[z0.u+x.v],val[z1.u+x.v]};
                                V small=__builtin_ia32_minpd(zx,yz),large=__builtin_ia32_maxpd(zx,yz);
                                V low=__builtin_ia32_minpd(small,pivot);
                                V second=__builtin_ia32_minpd(__builtin_ia32_maxpd(small,pivot),large);
                                V due={hole==at?0.:penalty0,hole==at+step?0.:penalty0};
                                V score=base+yz+zx-V{z0.lost,z1.lost}-V{double(dc0),double(dc1)}*unit;
                                V key=score-delay*low+.04*(xy+yz+zx-3.*low)-.5*__builtin_ia32_minpd(second+20.,due);
                                int flags=__builtin_ia32_movmskpd((V)((key>cutoff)|(score>peak)));
                                if(__builtin_expect(bool(flags),false)) {
                                    auto tryOne=[&](int k) __attribute__((always_inline)) {
                                        int owed=k?debt:debt0;
                                        if(owed) key[k]-=3;
                                        if((owed || k) && key[k]<=cutoff && (owed || score[k]<=peak)) return;
                                        long long dc=k?dc1:dc0;
                                        if(s.cost+dc>budget) return;
                                        int pos=at+k*step;
                                        const auto& z=w[pos];
                                        int l=reverse?pos:a0,m=reverse?a0:b0,r=reverse?b0:pos;
                                        int weak,focus;
                                        if(reverse && zx[k]==low[k]) weak=z.u+x.v,focus=l;
                                        else if(xy==low[k]) weak=x.u+y.v,focus=reverse?r:l;
                                        else if(reverse || yz[k]==low[k]) weak=y.u+z.v,focus=reverse?l+r-m:r;
                                        else weak=z.u+x.v,focus=l+r-m;
                                        if(owed) weak+=pitch*pitch;
                                        if(touched[weak]==stamp && height[weak]>=score[k]-1.e-6 && score[k]<=peak) return;
                                        accept(l,m,r,focus,weak,key[k],score[k],dc,owed);
                                    };
                                    if(flags&1) tryOne(0);
                                    if((flags&2) && both) tryOne(1);
                                }
                                if(!both) break;
                            }
                        };
                        if(s.debt) {
                            // 另一段的移动不再锁定断口，允许从障碍两侧任取满足依赖的补位点。
                            if(s.debt>0) {
                                for(int m=far+1;m<R && w[m-1].forward>0;++m) {
                                    int bound=std::max(L,m-w[m].back);
                                    for(int v:prev[p[m]]) bound=std::max(bound,position[v]+1);
                                    if(bound<=jam) expand(m,m+1,bound,true,true);
                                }
                            } else {
                                for(int l=jam-1;l>=L && w[l+1].back>0;--l) {
                                    int bound=std::min(R,l+1+w[l].forward);
                                    for(int v:next[p[l]]) bound=std::min(bound,int(position[v]));
                                    if(bound>far) expand(l,l+1,bound,false,true);
                                }
                            }
                            continue;
                        }
                        bool bits[502]={};
                        bool *used=bits+1;
                        int limit=R,room=n;
                        // 缩放活动块时，已在同一侧的依赖不再限制下一道切口。
                        for(int m=slot+1;m<R;++m) {
                            room=std::min(room,int(w[m-1].forward));
                            if(!room) break;
                            const auto& ns=succ[p[m-1]];
                            auto mark=[&](int u){
                                used[position[u]]=true;
                                limit=std::min(limit,int(position[u]));
                            };
                            for(int k=0;k<4;++k) mark(ns.v[k]);
                            if(ns.extra>0) for(int k=0;k<ns.extra;++k) mark(outArc[p[m-1]][k+4]);
                            if(limit<m) for(limit=m;limit<R && !used[limit];++limit) {}
                            expand(slot,m,std::min(limit,m+room));
                        }
                        unsigned distance=R-slot;
                        int tail=std::max(L,slot-std::max(int(across),int(w[slot].back)));
                        for(int l=slot-1;l>=tail;--l) {
                            distance=std::min(distance,unsigned(w[l].forward));
                            const auto& ns=succ[p[l]];
                            auto scan=[&](int u){distance=std::min(distance,unsigned(position[u]-slot));};
                            for(int k=0;k<4;++k) scan(ns.v[k]);
                            if(ns.extra>0) for(int k=0;k<ns.extra;++k) scan(outArc[p[l]][k+4]);
                            if(!distance) break;
                            expand(l,slot,slot+distance);
                        }
                        int free=n;
                        limit=L-1;
                        for(int m=slot-1;m>L;--m) {
                            free=std::min(free,int(w[m].back));
                            if(!free) break;
                            const auto& ns=pred[p[m]];
                            auto mark=[&](int u){
                                used[position[u]]=true;
                                limit=std::max(limit,int(position[u]));
                            };
                            for(int k=0;k<4;++k) mark(ns.v[k]);
                            if(ns.extra>0) for(int k=0;k<ns.extra;++k) mark(inArc[p[m]][k+4]);
                            if(limit>=m) for(limit=m-1;limit>=L && !used[limit];--limit) {}
                            expand(m,slot,std::max(limit+1,m-free),true);
                        }
                    }
                    for(auto& b:pending) {
                        if((int)heap.size()==width) {
                            if(b.key<=heap.front().key) continue;
                            std::pop_heap(heap.begin(),heap.end());
                            heap.pop_back();
                        }
                        heap.push_back(b);
                        std::push_heap(heap.begin(),heap.end());
                    }
                    count=heap.size();
                    for(int i=0;i<(int)heap.size();++i) {
                        auto& b=heap[i];
                        auto& child=layer[i];
                        child.p=front[b.from].p;
                        child.cost=b.cost; child.score=b.score; child.slot=b.slot; child.debt=b.debt;
                        child.place=front[b.from].place;
                        if(b.extra) {
                            exchange(child.p,b.l,b.r,-b.m,b.extra);
                            for(int i=b.l;i<b.r+b.extra;++i) child.place[child.p[i]]=i;
                        } else if(b.m<0) {
                            for(int i=0;i<-b.m;++i) {
                                std::swap(child.p[b.l+i],child.p[b.r+i]);
                                child.place[child.p[b.l+i]]=b.l+i;
                                child.place[child.p[b.r+i]]=b.r+i;
                            }
                        } else {
                            std::rotate(child.p.begin()+b.l,child.p.begin()+b.m,child.p.begin()+b.r);
                            for(int i=b.l;i<b.r;++i) child.place[child.p[i]]=i;
                        }
                        int h=front[b.from].debt?front[b.from].slot:front[b.from].scar;
                        if(h<0 || h==b.l || h==b.r || b.extra) h=-1;
                        else if(b.m>0) {
                            if(h==b.m) h=-1;
                            else if(b.l<h && h<b.r) h+=h<b.m?b.r-b.m:b.l-b.m;
                        } else {
                            if(h==b.l-b.m || h==b.r-b.m) h=-1;
                            else if(b.l<h && h<b.l-b.m) h+=b.r-b.l;
                            else if(b.r<h && h<b.r-b.m) h+=b.l-b.r;
                        }
                        child.scar=h;
                        auto remember=[&](int q) {
                            if(q!=b.slot && (child.scar<0 || edge(child.p,q)<edge(child.p,child.scar))) child.scar=q;
                        };
                        remember(b.l);
                        if(b.extra){
                            remember(b.l+b.extra);
                            remember(b.r+b.extra+b.m);
                            remember(b.r+b.extra);
                        } else {
                            remember(b.r);
                            if(b.m<0) {remember(b.l-b.m);remember(b.r-b.m);}
                            else remember(b.l+b.r-b.m);
                        }
                        if(edge(child.p,child.scar)<-20 && edge(child.p,child.scar)<edge(child.p,b.slot))
                            std::swap(child.slot,child.scar);
                    }
                    layer.swap(front);
                    if (peak>1.e-5 && (gather || depth>=3)) break;
                }
            }
        }

        if (anchors && refBest.cost <= budget && Clock::now() < bandEnd) {
            // 将排列切成互不相接的短段。每次送出一名成员，允许接收段完全重排。
            // 段内排列含一个待替换成员；复用其两条相邻边和该位置的前缀价格。
            auto gateCycle = [&](RefCandidate base, auto until, int width, int depth, int fan,
                             double slack, double price, int shortest) {
                const int stride=n+1;
                const double scale=std::max(1.,qsum+base.g),unit=scale/budget;
                std::vector<double> w(stride*stride);
                std::vector<long long> O(stride),P(stride),potential(stride);
                std::vector<int> low(n),high(n),region(n,-1),domain;
                auto arc=[&](int i,int j) {return w[i*stride+j];};
                for(int u=0;u<n;++u) {
                    for(int v=0;v<n;++v) w[u*stride+v]=gain[u][v]-.002*scale*risk[u][v];
                }
                struct Patch {
                    int left,right,before,after,hole,key;
                    long long length,rate;
                    double fixed;
                };
                int cap=std::min(7,width);
                std::vector<std::vector<Patch>> pool(n);
                struct Choice { float score=-1e30f; int patch=-1; };
                std::vector<Choice> matrix(n*n);
                std::vector<std::vector<int>> rows(n);
                std::vector<int> previous(n,-1),dirty(n),roots;
                std::vector<int> taboo(n,-1),expires(n,-1),moved;
                int stalls=0;
                for(int step=0;step<84 && Clock::now()<until;++step) {
                    const auto& p=base.p;
                    for(int i=0;i<n;++i) {
                        int u=p[i];
                        position[u]=i;
                        O[i+1]=O[i]+a[u].out;
                        P[i+1]=P[i]+a[u].pin;
                        potential[u]=O[i]*a[u].pin-P[i+1]*a[u].out;
                    }
                    for(int u:p) {
                        low[u]=a[u].left-1; high[u]=a[u].right-1;
                        for(int v:prev[u]) low[u]=std::max(low[u],position[v]+1);
                        for(int v:next[u]) high[u]=std::min(high[u],position[v]-1);
                    }
                    domain.clear();
                    roots.clear();
                    auto member=[&](int l,int key,int j){return p[l+((key>>(j*3))&7)];};
                    for(int l=0;l<n;) {
                        if(Clock::now()>=until) return;
                        if(a[p[l]].left==a[p[l]].right) {++l;continue;}
                        int r=l;
                        while(r<n && r-l<cap && a[p[r]].left!=a[p[r]].right) ++r;
                        bool changed=!std::equal(p.begin()+l,p.begin()+r,previous.begin()+l);
                        for(int i=l;i<r;++i) {
                            int u=p[i];
                            domain.push_back(u);
                            dirty[u]=changed;
                            region[u]=l;
                            if(changed) pool[u].clear();
                        }
                        if(!changed) {l=r+1;continue;}
                        int d=r-l,order[8],seen[8][8][8]={};
                        double baseline=0;
                        long long original=0;
                        int prevNode=l?p[l-1]:n,nextNode=r<n?p[r]:n;
                        for(int j=0;j<d;++j) {
                            order[j]=j;
                            int u=p[l+j];
                            baseline+=arc(j?p[l+j-1]:prevNode,u);
                            original+=(O[l+j]-O[l])*a[u].pin;
                        }
                        baseline+=arc(p[r-1],nextNode);
                        do {
                            int key=0,wrong=0,before=prevNode;
                            long long sum=0,dc=-original;
                            double value=-baseline;
                            for(int j=0;j<d;++j) {
                                key|=order[j]<<(3*j);
                                int u=p[l+order[j]];
                                if(low[u]>l+j || high[u]<l+j) ++wrong;
                                value+=arc(before,u);
                                before=u;
                                dc+=sum*a[u].pin;
                                sum+=a[u].out;
                            }
                            if(wrong>1) continue;
                            value+=arc(before,nextNode)-unit*price*dc;
                            long long length=0,rate=0;
                            for(int j=0;j<d;++j) {
                                int u=p[l+order[j]];
                                rate+=a[u].pin;
                                if(!wrong || low[u]>l+j || high[u]<l+j) {
                                    int b=j?p[l+order[j-1]]:prevNode, e=j+1==d?nextNode:p[l+order[j+1]];
                                    double f=value-arc(b,u)-arc(u,e);
                                    auto& opts=pool[u];
                                    int& known=seen[order[j]][j?order[j-1]:d][j+1==d?d:order[j+1]];
                                    if(!known) {
                                        opts.push_back({l,r,b,e,l+j,key,length,rate,f});
                                        known=int(opts.size());
                                    } else if(f>opts[known-1].fixed)
                                        opts[known-1]={l,r,b,e,l+j,key,length,rate,f};
                                }
                                length+=a[u].out;
                            }
                        } while(std::next_permutation(order,order+d));
                        l=r+1;
                    }
                    for(int u:domain) {
                        if(Clock::now()>=until) return;
                        auto& row=rows[u];
                        row.clear();
                        auto choices=matrix.data()+u*n;
                        for(int v:domain) {
                            auto& c=choices[v];
                            if(region[u]==region[v] || region[v]>high[u] || region[v]+cap-1<low[u]) {
                                c={};
                                continue;
                            }
                            if(dirty[u] || dirty[v]) {
                                c={};
                                long long dx=a[u].out-a[v].out,dy=a[u].pin-a[v].pin;
                                for(int h=0;h<int(pool[v].size());++h) {
                                    const auto& b=pool[v][h];
                                    if(b.hole<low[u] || b.hole>high[u]) continue;
                                    long long dc=dy*(O[b.left]+b.length)-dx*(P[b.left]+b.rate)-potential[u]+potential[v];
                                    double val=b.fixed+arc(b.before,u)+arc(u,b.after)-price*unit*dc;
                                    if(val>c.score) c={float(val),h};
                                }
                            }
                            if(c.patch>=0) row.push_back(v);
                        }
                        int take=std::min(fan,int(row.size()));
                        std::partial_sort(row.begin(),row.begin()+take,row.end(),
                                          [&](int i,int j){return choices[i].score>choices[j].score;});
                        row.resize(take);
                        if(take && choices[row[0]].score>-slack) roots.push_back(u);
                    }
                    int path[9],ticks=0;
                    double best=-12;
                    RefCandidate keeper;
                    std::vector<unsigned char> used(n);
                    auto close=[&](int k,double merit) {
                        if(merit<best-3.) return;
                        auto trial=p;
                        for(int i=0;i<k;++i) {
                            int u=path[i],v=path[(i+1)%k];
                            const auto& b=pool[v][matrix[u*n+v].patch];
                            for(int x=b.left;x<b.right;++x)
                                trial[x]=x==b.hole?u:member(b.left,b.key,x-b.left);
                        }
                        auto c=evaluate(trial);
                        if(c.cost>budget || c.f<=base.f+best/scale+1e-12) return;
                        if(c.f<=refBest.f+1e-12) {
                            for(int j=0;j<k;++j) {
                                int u=path[j],v=path[(j+1)%k];
                                if(expires[u]>=step && taboo[u]==region[v]) return;
                            }
                        }
                        for(int i=0;i<n;++i)
                            if(position[i]+1<a[i].left || position[i]+1>a[i].right) return;
                        for(auto [u,v]:edges) if(position[u]>=position[v]) return;
                        keeper=c;
                        moved.assign(path,path+k);
                        best=(c.f-base.f)*scale;
                    };
                    bool timed=false;
                    auto extend=[&](auto&& self,int len,double merit)->void {
                        if(!(++ticks&127) && Clock::now()>=until) {timed=true;return;}
                        int u=path[len-1];
                        auto row=matrix.data()+u*n;
                        if(len>=shortest && row[path[0]].patch>=0) close(len,merit+row[path[0]].score);
                        if(len>=depth || len>=7) return;
                        for(int v:rows[u]) {
                            if(used[region[v]]) continue;
                            double total=merit+row[v].score;
                            if(total<-slack || timed) break;
                            used[region[v]]=1;
                            path[len]=v;
                            self(self,len+1,total);
                            used[region[v]]=0;
                        }
                    };
                    for(int u:roots) {
                        if(timed) break;
                        path[0]=u;
                        used[region[u]]=1;
                        extend(extend,1,0.);
                        used[region[u]]=0;
                    }
                    if(keeper.p.empty()) break;
                    if(keeper.f>refBest.f+1e-12) {
                        refRecord(keeper);
                        stalls=0;
                    } else if(++stalls>=14 || keeper.f<refBest.f-35./scale) break;
                    for(int u:moved) {
                        taboo[u]=region[u];
                        expires[u]=step+4;
                    }
                    previous=p;
                    base=keeper;
                }
            };
            const auto ringStop=std::min(bandEnd,Clock::now()+std::chrono::milliseconds(200));
            gateCycle(refBest,ringStop,6,6,10,5.,1.,2);
        }

        if (useBand && !extendSeam && refBest.cost <= budget) {
        // 弱连接处切成片段，对相同剩余集合和末段只留最好前缀。
        using Mask = unsigned long long;
        constexpr int D=37, beam=40;
        struct State { Mask rem; int tail, from, pos; long long out, pin; double value; };
        std::vector<State> stages[D];
        std::vector<int> who(n), mark(n+1), slot(8192), used(8192);
        std::vector<Mask> active(n+1), expired(n+1);
        int epoch=0;
        std::vector<int> donor(n,-1);
        for (int turn=1;Clock::now()<bandEnd;++turn) {
            // 翻转时同时反向边、镜像窗口，并交换 out 和 pin，逆序成本不变。
            const bool rev=draw(2);
            auto p=refBest.p;
            if (rev) std::reverse(p.begin(),p.end());
            const double scale=std::max(1.,qsum+refBest.g), unit=.5*scale*invBudget;
            const int k=std::min(n,D-1);
            int span=std::min(n,k+draw(k*(1<<draw(3))));
            int L=draw(n-span+1), R=L+span;
            auto edge=[&](int i,int j) {
                if (!i || j==n) return 0.;
                int u=p[i-1], v=p[j]; if (rev) std::swap(u,v);
                return gain[u][v]-.002*scale*risk[u][v];
            };
            int b[D]={L};
            b[k]=R;
            int firstCut=1;
            if (evolve && draw(100)<70) {
                int id=partner(refBest);
                if (id>=0) {
                    const auto& q=pool[id].p;
                    if (rev) {
                        donor[q.front()]=-1;
                        for (int i=1;i<n;++i) donor[q[i]]=q[i-1];
                    } else {
                        donor[q.back()]=-1;
                        for (int i=1;i<n;++i) donor[q[i-1]]=q[i];
                    }
                    for (int i=L;i<R;++i) position[p[i]]=i;
                    std::vector<std::pair<double,int>> choices;
                    // 父本提供候选接力。只有末端和起点都切开，该边才可能被恢复。
                    for(int x=L+1;x<R;++x) {
                        int v=donor[p[x-1]];
                        if (v<0) continue;
                        int y=position[v];
                        if(y<=L || y>=R || p[y]!=v || x==y) continue;
                        double value=edge(x,y)-.5*(edge(x,x)+edge(y,y))+.01*draw(600);
                        choices.emplace_back(-value,x);
                    }
                    int count=std::min(13,int(choices.size()));
                    std::partial_sort(choices.begin(),choices.begin()+count,choices.end());
                    for(int j=0;j<count && firstCut+2<k;++j) {
                        int x=choices[j].second, y=position[donor[p[x-1]]];
                        for(int z:{x,y}) if(mark[z]!=turn) b[firstCut++]=z,mark[z]=turn;
                        if (!draw(3)) {
                            int z=draw(2)?x-1-draw(5):y+1+draw(5);
                            if (z>L && z<R && mark[z]!=turn) b[firstCut++]=z,mark[z]=turn;
                        }
                    }
                }
            }
            for (int t=firstCut;t<k;++t) {
                int x=-1;
                for (int c=0;c<4;++c) {
                    int y=1+L+draw(span-1);
                    if (mark[y]!=turn && (x<0 || edge(y,y)<edge(x,x))) x=y;
                }
                if (x<0) {
                    do x=1+L+draw(span-1); while (mark[x]==turn);
                }
                mark[x]=turn;
                b[t]=x;
            }
            std::sort(b+1,b+k);
            int lo[D]={},hi[D], width[D]={};
            Mask need[D]={};
            long long out[D]={},pin[D]={}, po[D]={},pp[D]={};
            for (int i=0;i<n;++i) position[p[i]]=i;
            for (int x=0;x<k;++x) {
                hi[x]=R;
                width[x]=b[x+1]-b[x];
                for (int i=b[x];i<b[x+1];++i) {
                    int u=p[i]; who[u]=x;
                    lo[x]=std::max(lo[x],(rev?n-a[u].right:a[u].left-1)-i+b[x]);
                    hi[x]=std::min(hi[x],(rev?n-a[u].left:a[u].right-1)-i+b[x]);
                    out[x]+=a[u].out;
                    pin[x]+=a[u].pin;
                    for (int v:(rev?next[u]:prev[u])) if (position[v]>=L && who[v]!=x)
                        need[x]|=1ull<<who[v];
                }
                if (rev) std::swap(out[x],pin[x]);
                po[x+1]=po[x]+out[x];
                pp[x+1]=pp[x]+pin[x];
            }
            // 先沿依赖边收紧窗口，位集记录可选和已过期的片段。
            for(int i=L;i<=R;++i) active[i]=expired[i]=0;
            for(int x=0;x<k;++x) {
                for(Mask r=need[x];r;r&=r-1) {
                    int y=__builtin_ctzll(r);
                    lo[x]=std::max(lo[x],lo[y]+width[y]);
                }
            }
            for(int x=k-1;x>=0;--x) {
                for(Mask r=need[x];r;r&=r-1) {
                    int y=__builtin_ctzll(r);
                    hi[y]=std::min(hi[y],hi[x]-width[y]);
                }
                active[std::max(L,lo[x])]|=1ull<<x;
                if(hi[x]<R) expired[hi[x]+1]|=1ull<<x;
            }
            for(int i=L+1;i<=R;++i) {
                expired[i]|=expired[i-1];
                active[i]=(active[i]|active[i-1])&~expired[i];
            }
            double s[D][D],bridge[D][D];
            // 原连接的两端各承担一半损失，完整路径恰好扣除一次。
            Mask allow[D]={};
            for (int i=0;i<=k;++i) {
                int left=i==k?L:b[i+1];
                for (int j=0;j<=k;++j) {
                    s[i][j]=edge(left,b[j])-.5*edge(left,left)-.5*edge(b[j],b[j]);
                    if (s[i][j]>=-30.) allow[i]|=1ull<<j;
                    bridge[i][j]=.1*std::max(-60.,s[i][j]);
                }
            }
            stages[0]={{(1ull<<k)-1,k,0,L,0,0,0.}};
            for (int t=0;t<k;++t) {
                auto& q=stages[t+1];
                q.clear(); ++epoch;
                for (int j=0;j<int(stages[t].size());++j) {
                    const auto& h=stages[t][j];
                    Mask opt=h.rem&active[h.pos];
                    // 留下尚未安排的第一个原始片段，末八段放开剪枝。
                    if(k-t>8) opt&=allow[h.tail]|(-h.rem & h.rem);
                    for (Mask r=opt;r;r&=r-1) {
                        int x=__builtin_ctzll(r), at=h.pos+width[x];
                        if ((need[x]&h.rem) || (expired[at]&h.rem&~(1ull<<x))) continue;
                        double v=h.value+s[h.tail][x]-unit*((h.out-po[x])*pin[x]-(h.pin-pp[x])*out[x]);
                        // 暂把剩余片段按原顺序接回，估计填补断口的代价。
                        // 只更新发生改变的连接；路径完成时所有估计项相消。
                        int first=__builtin_ctzll(h.rem);
                        if (t+1==k) v+=s[x][k]-bridge[h.tail][x]-bridge[x][k];
                        else if(x==first) v-=bridge[h.tail][x];
                        else {
                            int before=63-__builtin_clzll(h.rem&((1ull<<x)-1));
                            int after=__builtin_ctzll((h.rem|(1ull<<k))&(-2ull<<x));
                            v+=bridge[x][first]+bridge[before][after]-bridge[h.tail][first]-bridge[before][x]-bridge[x][after];
                        }
                        Mask key=h.rem*56+x;
                        int id=(key^(key>>18)^(key>>36))&8191;
                        if (used[id]!=epoch || q[slot[id]].tail!=x || q[slot[id]].rem!=(h.rem^(1ull<<x))) {
                            used[id]=epoch; slot[id]=int(q.size()); q.emplace_back();
                        } else if (q[slot[id]].value>=v) continue;
                        q[slot[id]]={h.rem^(1ull<<x),x,j,at,h.out+out[x],h.pin+pin[x],v};
                    }
                }
                if (int(q.size())>beam) {
                    std::nth_element(q.begin(),q.begin()+beam,q.end(),[](auto& x,auto& y){return x.value>y.value;});
                    q.resize(beam);
                }
            }
            auto& finals=stages[k];
            int id=-1;
            for (int i=0;i<int(finals.size());++i)
                if(finals[i].value>1e-8 && (id<0 || finals[i].value>finals[id].value)) id=i;
            if (id<0) continue;
            auto trial=p;
            auto dst=trial.begin()+R;
            for (int i=k;i>0;--i) {
                const auto& h=stages[i][id];
                int x=h.tail;
                dst=std::copy_backward(p.begin()+b[x],p.begin()+b[x+1],dst);
                id=h.from;
            }
            if(rev) std::reverse(trial.begin(),trial.end());
            refRecord(evaluate(trial));
        }

        }
        for (int u : refBest.p) std::cout << u + 1 << ' ';
        std::cout << '\n';
        return 0;
    }


    // Finish small instances with a deterministic segment-exchange pass.
    // Unlike the random move loop, this checks every contiguous A|B -> B|A
    // move and keeps only a strict official-objective improvement.
    if (n <= 32 && !best.empty()) {
        auto legalMeasured = [&](const std::vector<int>& order, long long& cost,
                                 double& g, double& e) {
            std::vector<int> pos;
            measure(order, pos, cost, g, e);
            if (cost > budget) return false;
            for (int u = 0; u < n; ++u) {
                if (pos[u] + 1 < a[u].left || pos[u] + 1 > a[u].right) return false;
            }
            for (int u = 0; u < n; ++u) {
                for (int v : next[u]) if (pos[u] >= pos[v]) return false;
            }
            return true;
        };
        std::vector<int> currentBest = best;
        long long currentCost = 0;
        double currentGain = 0, currentRisk = 0;
        if (legalMeasured(currentBest, currentCost, currentGain, currentRisk)) {
            double currentValue = objective(currentCost, currentGain, currentRisk);
            for (int pass = 0; pass < 4; ++pass) {
                double passValue = currentValue;
                std::vector<int> passBest = currentBest;
                for (int l = 0; l < n; ++l) {
                    for (int mid = l + 1; mid < n; ++mid) {
                        for (int r = mid + 1; r <= n; ++r) {
                            std::vector<int> candidate = currentBest;
                            std::rotate(candidate.begin() + l, candidate.begin() + mid,
                                        candidate.begin() + r);
                            long long candidateCost = 0;
                            double candidateGain = 0, candidateRisk = 0;
                            if (!legalMeasured(candidate, candidateCost, candidateGain, candidateRisk)) continue;
                            const double value = objective(candidateCost, candidateGain, candidateRisk);
                            if (value > passValue + 1e-12) {
                                passValue = value;
                                passBest = std::move(candidate);
                            }
                        }
                    }
                }
                if (passValue <= currentValue + 1e-12) break;
                currentBest = std::move(passBest);
                currentValue = passValue;
                legalMeasured(currentBest, currentCost, currentGain, currentRisk);

                best = currentBest;
            }
        }
    }

    for (int u : best) std::cout << u + 1 << ' ';
    std::cout << '\n';
}
