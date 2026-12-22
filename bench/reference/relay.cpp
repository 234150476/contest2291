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

int main() {
	using Clock = std::chrono::steady_clock;
	const auto stop = Clock::now() + std::chrono::milliseconds(2490);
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

	std::uint64_t seed = 0x9e3779b97f4a7c15ULL + n;
	auto mixSeed = [&seed](std::uint64_t value) {
		value += 0x9e3779b97f4a7c15ULL;
		value = (value ^ (value >> 30)) * 0xbf58476d1ce4e5b9ULL;
		value = (value ^ (value >> 27)) * 0x94d049bb133111ebULL;
		value ^= value >> 31;
		seed ^= value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
	};
	mixSeed(static_cast<std::uint64_t>(initial));
	mixSeed(static_cast<std::uint64_t>(budget));
	for (const auto& x : a) {
		mixSeed(static_cast<std::uint64_t>(std::llround(x.q * 1000.0)));
		mixSeed(static_cast<std::uint64_t>(x.out));
		mixSeed(static_cast<std::uint64_t>(x.pin));
		mixSeed(static_cast<std::uint64_t>(x.pout));
		mixSeed(static_cast<std::uint64_t>(x.left));
		mixSeed(static_cast<std::uint64_t>(x.right));
	}
	for (const auto& row : gain)
		for (double x : row) mixSeed(static_cast<std::uint64_t>(std::llround(x * 1000.0)));
	for (const auto& row : risk)
		for (double x : row) mixSeed(static_cast<std::uint64_t>(std::llround(x * 1000.0)));
	for (const auto& [u, v] : edges) {
		mixSeed(static_cast<std::uint64_t>(u + 1));
		mixSeed(static_cast<std::uint64_t>(v + 1));
	}
	std::mt19937_64 rng(seed);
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

	std::vector<int> best;
	std::vector<std::vector<int>> greedyStarts;
	double bestValue = -1e100;
	std::vector<int> cheapest;
	long long cheapestCost = std::numeric_limits<long long>::max();
	const double riskScale = 0.002 * (qsum + 85 * (n - 1));

	if (n <= 22) {
		// 两组随机序列共用相同的截止期与成本规则。
		auto construct = [&](auto& engine) {
			for (int mode = 0; mode < 32; ++mode) {
				std::vector<int> due(n + 1);
				for (auto& x : a) ++due[x.right];
				std::vector<int> d = indegree, order;
				std::vector<char> used(n);
				int last = -1;
				bool ok = true;
				for (int k = 1; k <= n; ++k) {
					int chosen = -1, deadline = n + 1;
					// 最早饱和的截止区间必须全部留给区间内到期的节点。
					int limit = n, count = 0;
					for (int t = k; t <= n; ++t) {
						count += due[t];
						if (count == t - k + 1) { limit = t; break; }
					}
					double bestKey = -1e100;
					for (int u = 0; u < n; ++u) {
						if (used[u] || d[u] || a[u].left > k || a[u].right < k) continue;
						if (a[u].right > limit) continue;
						if (mode < 8 && a[u].right < deadline) {
							deadline = a[u].right;
							chosen = -1;
							bestKey = -1e100;
						}
						if (mode < 8 && a[u].right != deadline) continue;
						double ratio = std::log((a[u].out + 1.0) / a[u].pin);
						double edge = last < 0 ? 0 : gain[last][u] - riskScale * risk[last][u];
						double jitter = std::uniform_real_distribution<double>(-0.5, 0.5)(engine);
						double cw = (mode % 5 == 0 ? 0.7 : mode % 5 == 1 ? 1.5 : mode % 5 == 2 ? 3.0 : mode % 5 == 3 ? 6.0 : 10.0);
						double ew = mode < 12 ? 0 : (mode / 5) * 0.25;
						double key = -cw * ratio + ew * edge + jitter * (mode % 5 == 4 ? 2.0 : 0.02);
						if (key > bestKey) bestKey = key, chosen = u;
					}
					if (chosen < 0) { ok = false; break; }
					order.push_back(chosen);
					--due[a[chosen].right];
					used[chosen] = 1;
					last = chosen;
					for (int v : next[chosen]) --d[v];
				}
				if (!ok) continue;
				std::vector<int> pos;
				long long cost;
				double g, e;
				measure(order, pos, cost, g, e);
				if (cost < cheapestCost) cheapestCost = cost, cheapest = order;
				if (cost <= budget) {
					double value = objective(cost, g, e);
					if (value > bestValue) bestValue = value, best = order;
					if (std::find(greedyStarts.begin(), greedyStarts.end(), order) == greedyStarts.end())
						greedyStarts.push_back(order);
				}
			}
		};
		construct(rng);
		std::mt19937 referenceRng(2291);
		construct(referenceRng);
	}

	if (cheapest.empty()) {
		std::vector<int> d = indegree, order;
		std::vector<char> used(n);
		for (int k = 1; k <= n; ++k) {
			int u = -1;
			for (int v = 0; v < n; ++v) if (!used[v] && !d[v] && a[v].left <= k && a[v].right >= k &&
				(u < 0 || a[v].right < a[u].right)) u = v;
			if (u < 0) break;
			order.push_back(u); used[u] = 1;
			for (int v : next[u]) --d[v];
		}
		cheapest = order;
		if (static_cast<int>(cheapest.size()) != n) {
			for (int i = 0; i < n; ++i) std::cout << i + 1 << (i + 1 == n ? '\n' : ' ');
			return 0;
		}
	}
	std::vector<int> current;
	std::vector<int> position(n);
	auto refresh = [&]() {
		for (int k = 0; k < n; ++k) position[current[k]] = k;
	};
	const int iterations = std::min(1600000, 4000 + n * 4500);
	std::vector<std::pair<double, std::vector<int>>> rankedStarts;
	for (const auto& order : greedyStarts) {
		std::vector<int> pos;
		long long cost;
		double g, e;
		measure(order, pos, cost, g, e);
		rankedStarts.push_back({objective(cost, g, e), order});
	}
	std::sort(rankedStarts.begin(), rankedStarts.end(), [](const auto& lhs, const auto& rhs) {
		return lhs.first > rhs.first;
	});
	if (best.empty() || rankedStarts.empty()) {
		std::vector<int> pos;
		long long cost;
		double g, e;
		measure(cheapest, pos, cost, g, e);
		current = cheapest;
		rankedStarts.push_back({cost <= budget ? objective(cost, g, e) : -1e100, cheapest});
	}
	if (!best.empty() && (rankedStarts.empty() || rankedStarts.front().second != best))
		rankedStarts.insert(rankedStarts.begin(), {bestValue, best});
	const std::size_t startLimit = n <= 22 ? 16 : 4;
	if (rankedStarts.size() > startLimit) rankedStarts.resize(startLimit);
	if (rankedStarts.size() == 1 && n > 10) rankedStarts.push_back({bestValue, rankedStarts.front().second});
	auto getMove = [&](int from, int to, Move& mv) {
		if (from == to) return false;
		int x = current[from];
		if (to + 1 < a[x].left || to + 1 > a[x].right) return false;
		mv.cost = 0; mv.gain = 0; mv.risk = 0;
		auto add = [&](int u, int v, double sign) {
			if (u >= 0 && v >= 0) mv.gain += sign * gain[u][v], mv.risk += sign * risk[u][v];
		};
		if (from < to) {
			for (int v : next[x]) if (position[v] <= to) return false;
			for (int t = from + 1; t <= to; ++t) {
				int y = current[t];
				if (a[y].left > t) return false;
				mv.cost += a[y].out * a[x].pin - a[x].out * a[y].pin;
			}
			int p = from ? current[from - 1] : -1;
			int y = current[from + 1];
			int z = current[to];
			int s = to + 1 < n ? current[to + 1] : -1;
			add(p, x, -1); add(x, y, -1); add(z, s, -1);
			add(p, y, 1); add(z, x, 1); add(x, s, 1);
		} else {
			for (int u : prev[x]) if (position[u] >= to) return false;
			for (int t = to; t < from; ++t) {
				int y = current[t];
				if (a[y].right < t + 2) return false;
				mv.cost += a[x].out * a[y].pin - a[y].out * a[x].pin;
			}
			int p = to ? current[to - 1] : -1;
			int y = current[to];
			int z = current[from - 1];
			int s = from + 1 < n ? current[from + 1] : -1;
			add(p, y, -1); add(z, x, -1); add(x, s, -1);
			add(p, x, 1); add(x, y, 1); add(z, s, 1);
		}
		return true;
	};

	// For the small and medium instances used by the local benchmark, keep a
	// wide prefix beam in addition to the stochastic neighborhood search.
	// A prefix state is fully determined by its used set, last agent, cost and
	// adjacent gain/risk; expanding it preserves every hard constraint.
	if (n <= 22) {
		struct BeamState {
			std::uint64_t mask = 0;
			int last = -1;
			long long cost = 0;
			double g = 0;
			double e = 0;
			double rank = -1e100;
			std::array<int, 22> order{};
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
		std::vector<unsigned char> refEdge(static_cast<std::size_t>(n) * n, 0);
		std::vector<double> refGain(static_cast<std::size_t>(n) * n);
		std::vector<double> refRisk(static_cast<std::size_t>(n) * n);
		for (int u = 0; u < n; ++u) {
			for (int v = 0; v < n; ++v) {
				refGain[static_cast<std::size_t>(u) * n + v] = gain[u][v];
				refRisk[static_cast<std::size_t>(u) * n + v] = risk[u][v];
			}
		}
		for (const auto& [u, v] : edges) refEdge[static_cast<std::size_t>(u) * n + v] = 1;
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
						+ beta * std::log1p(static_cast<double>(a[u].out) / a[u].pin)
						+ 0.25 * (refRng() * (1.0 / 4294967296.0));
					if (last >= 0 && attempt > 0) key += (attempt % 4)
						* (refRisk[static_cast<std::size_t>(last) * n + u]
						   - 0.02 * refGain[static_cast<std::size_t>(last) * n + u]);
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
		// 稀疏协作：沿收益边提议新连接，优先在已有链的边界切开。
		std::vector<std::pair<int, int>> strong;
		int active = 0, dense = 0;
		for (int u = 0; u < n && dense <= 8 * n; ++u) {
			for (int v = 0; v < n; ++v) dense += gain[u][v] > 45;
			bool has = false;
			for (int v = 0; v < n; ++v) if (gain[u][v] > 45 && u != v && !refEdge[v*n+u] &&
				a[u].left < a[v].right && a[u].right + 1 >= a[v].left) {
				strong.emplace_back(u, v);
				has = true;
			}
			active += has;
		}
		const bool sparseMode = m && active * 2 >= n && dense <= 8 * n;
		// 先用前缀和与三条边的增量判断是否值得移动，接受后只更新受影响的区间。
		std::vector<long long> runningOut(n + 1), runningPin(n + 1);
		auto refresh = [&](const std::vector<int>& p, int l, int r) {
			for (int i = l; i < r; ++i) {
				const auto& x = a[p[i]];
				position[p[i]] = i;
				runningOut[i + 1] = runningOut[i] + x.out;
				runningPin[i + 1] = runningPin[i] + x.pin;
			}
		};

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
		auto refMoveBlock = [&](RefCandidate& candidate, int l, int mid, int r, double temp) {
			const long long deltaCost = (runningOut[r] - runningOut[mid]) * (runningPin[mid] - runningPin[l])
									  - (runningOut[mid] - runningOut[l]) * (runningPin[r] - runningPin[mid]);
			if (candidate.cost <= budget && candidate.cost + deltaCost > budget) return;
			auto edgeValue = [&](const std::vector<double>& matrix, int x, int y) {
				return (x >= 0 && y >= 0) ? matrix[static_cast<std::size_t>(x) * n + y] : 0.0;
			};
			const int before = l ? candidate.p[l - 1] : -1;
			const int firstRight = candidate.p[mid];
			const int lastRight = candidate.p[r - 1];
			const int lastLeft = candidate.p[mid - 1];
			const int after = r < n ? candidate.p[r] : -1;
			double deltaGain = edgeValue(refGain, lastRight, candidate.p[l])
				- edgeValue(refGain, lastLeft, firstRight);
			double deltaRisk = edgeValue(refRisk, lastRight, candidate.p[l])
				- edgeValue(refRisk, lastLeft, firstRight);
			if (before >= 0) {
				deltaGain += edgeValue(refGain, before, firstRight) - edgeValue(refGain, before, candidate.p[l]);
				deltaRisk += edgeValue(refRisk, before, firstRight) - edgeValue(refRisk, before, candidate.p[l]);
			}
			if (after >= 0) {
				deltaGain += edgeValue(refGain, lastLeft, after) - edgeValue(refGain, lastRight, after);
				deltaRisk += edgeValue(refRisk, lastLeft, after) - edgeValue(refRisk, lastRight, after);
			}
			const double oldQuality = qsum + candidate.g;
			const double newQuality = oldQuality + deltaGain;
			const double price = double(deltaCost) * invBudget;
			const double penalty = price + 0.002 * deltaRisk;
			double delta = 0., cutoff = 0.;
			if (sparseMode) {
				delta = std::log(std::max(1e-24,newQuality)) - std::log(std::max(1e-24,oldQuality))
					- double(deltaCost) / budget - 0.002 * deltaRisk;
				const double change = candidate.cost > budget ? -double(deltaCost) / budget : delta;
				if (change < 0 && refRng() * (1. / 4294967296.) >= std::exp(change / temp)) return;
			} else {
				cutoff = temp * logProb[draw(8192)];
				if (candidate.cost > budget) {
					if (-price < cutoff) return;
				} else if (oldQuality > 0 && deltaGain < (penalty + cutoff) * oldQuality) return;
			}
			for (int i = l; i < mid; ++i) {
				int u = candidate.p[i];
				if (i + 1 + r - mid > a[u].right) return;
				if (mid - l <= r - mid)
					for (int v : next[u]) if (position[v] >= mid && position[v] < r) return;
			}
			for (int j = mid; j < r; ++j) {
				int v = candidate.p[j];
				if (j + 1 - (mid - l) < a[v].left) return;
				if (mid - l > r - mid)
					for (int u : prev[v]) if (position[u] >= l && position[u] < mid) return;
			}
			if (!sparseMode) {
				delta = oldQuality > 0 && newQuality > 0
					? std::log(newQuality / oldQuality) - penalty
					: objective(candidate.cost + deltaCost, candidate.g + deltaGain, candidate.e + deltaRisk) - candidate.f;
				if (candidate.cost <= budget && delta < cutoff) return;
			}
			std::rotate(candidate.p.begin() + l, candidate.p.begin() + mid, candidate.p.begin() + r);
			refresh(candidate.p, l, r);
			candidate.cost += deltaCost;
			candidate.g += deltaGain;
			candidate.e += deltaRisk;
			candidate.f = oldQuality > 0 && newQuality > 0 ? candidate.f + delta
				: objective(candidate.cost, candidate.g, candidate.e);
			refRecord(candidate);
		};

		// 最多保留 16 条有希望的出边；只影响提议，不改变接受条件。
		const int fanout = std::min(16, n - 1);
		std::vector<std::vector<int>> links(n);
		for (int u = 0; u < n; ++u) {
			auto& row = links[u];
			for (int v = 0; v < n; ++v)
				if (u != v && !refEdge[v * n + u] && a[u].left < a[v].right
					&& a[u].right + 1 >= a[v].left) row.push_back(v);
			auto merit = [&](int v) { return gain[u][v] - riskScale * risk[u][v]; };
			const int count = std::min(fanout, static_cast<int>(row.size()));
			std::partial_sort(row.begin(), row.begin() + count, row.end(),
				[&](int x, int y) { return merit(x) > merit(y); });
			row.resize(count);
		}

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
		const bool swapMode = m && std::count_if(a.begin(),a.end(),[&](const Agent& x) { return x.right-x.left < n/2; }) > n/6;
		// 保持两段长度不变，交换短块可越过卡住区间旋转的中间窗口。
		auto swapFixed = [&](RefCandidate& c, int l, int r, double temp) {
			if (l == n || l == r) return;
			if (l > r) std::swap(l,r);
			const int cap=std::min({r-l,n-r,10});
			int len=1;
			if (draw(2)) {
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
			const long long b = runningOut[x]-runningOut[l], d = runningOut[y]-runningOut[r];
			const long long bp = runningPin[x]-runningPin[l], dp = runningPin[y]-runningPin[r];
			const long long dc = d*bp - b*dp + (d-b)*(runningPin[r]-runningPin[x])
							   + (bp-dp)*(runningOut[r]-runningOut[x]);
			if (c.cost+dc > budget) return;
			auto diff = [&](const std::vector<double>& mat) {
				auto edge = [&](int a, int b) { return a<0 || b==n ? 0. : mat[c.p[a]*n+c.p[b]]; };
				double value = edge(l-1,r) - edge(l-1,l) + edge(x-1,y) - edge(y-1,y);
				if (x==r) return value + edge(y-1,l) - edge(x-1,r);
				return value + edge(y-1,x) - edge(x-1,x) + edge(r-1,l) - edge(r-1,r);
			};
			double dg = diff(refGain), de = diff(refRisk);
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
			auto value=[&](int a, int b) {
				if (a<0 || b==n) return 0.;
				int x=c.p[a]*n+c.p[b];
				return refGain[x]-.002*scale*refRisk[x];
			};
			auto tryCut=[&](int l,int m,int r) {
				if (l>=m || m>=r) return;
				if (a[c.p[m-1]].right<r || a[c.p[m]].left>l+1) return;
				long long dc=(runningOut[r]-runningOut[m])*(runningPin[m]-runningPin[l])
							-(runningOut[m]-runningOut[l])*(runningPin[r]-runningPin[m]);
				if (c.cost+dc>budget) return;
				double key=value(l-1,m)+value(r-1,l)+value(m-1,r)
						  -value(l-1,l)-value(m-1,m)-value(r-1,r)-scale*dc*invBudget;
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
		auto proposeLink = [&](RefCandidate& candidate, int i, double temp) {
			const auto& row = links[candidate.p[i]];
			if (row.empty()) return;
			const int j = position[row[draw(row.size())]];
			if (j == i + 1) return;
			const int len = draw(3) ? 1 : 2 + static_cast<int>(draw(6));
			if (j > i) {
				if (draw(2))
					refMoveBlock(candidate, i + 1, j, std::min(n, j + len), temp);
				else
					refMoveBlock(candidate, std::max(0, i + 1 - len), i + 1, j, temp);
			} else {
				const int size = std::min(len, i - j);
				refMoveBlock(candidate, j, (draw(2)) ? j + size : i + 1 - size, i + 1, temp);
			}
		};
		if (sparseMode) {
			const int pairs = static_cast<int>(strong.size());
			for (int i = 0; i < pairs; ++i) {
				const auto [u,v] = strong[i];
				double value = gain[u][v] - riskScale * risk[u][v];
				if (value > 70) strong.emplace_back(u,v);
				if (value > 80) strong.emplace_back(u,v);
				if (value > 85) strong.emplace_back(u,v);
			}
			unsigned state = 16704889;
			auto pick = [&](int limit) {
				state ^= state << 13; state ^= state >> 17; state ^= state << 5;
				return int((std::uint64_t(state) * limit) >> 32);
			};
			for (int run = 0; Clock::now() < stop; ++run) {
				RefCandidate cur = refBest;
				refresh(cur.p, 0, n);
				auto linked = [&](int b) {
					return b && b < n && gain[cur.p[b-1]][cur.p[b]] > 45;
				};
				auto head = [&](int b) {
					while (linked(b)) --b;
					return b;
				};
				auto tail = [&](int b) {
					while (linked(b)) ++b;
					return b;
				};
				double upper = run ? (run % 3 == 1 ? .092 : run % 3 == 2 ? .19 : .28) : .36;
				for (int phase = 0; phase < 100 && Clock::now() < stop; ++phase) {
					const double temp = upper * std::pow(.006 / upper, phase / 99.) / n;
					for (int it = 0; it < 24 * n; ++it) {
						if (pick(4)) {
							const auto [u,v] = strong[pick(strong.size())];
							const int x = position[u] + 1, y = position[v];
							if (x == y) continue;
							if (x < y) {
								if (pick(2)) {
									int z = pick(4) ? tail(y+1) : std::min(n, y+1+pick(5));
									refMoveBlock(cur, x, y, z, temp);
								} else {
									int z = pick(4) ? head(x-1) : std::max(0, x-1-pick(5));
									refMoveBlock(cur, z, x, y, temp);
								}
							} else {
								int z = pick(2) ? tail(y+1) : head(x-1);
								if (z <= y || z >= x || !pick(4)) z = y+1+pick(x-y-1);
								refMoveBlock(cur, y, z, x, temp);
							}
						} else {
							int i = pick(n);
							int j = pick(3) ? std::clamp(i + pick(51) - 25, 0, n-1) : pick(n);
							if (i > j) std::swap(i,j);
							if (i == j) continue;
							int l = head(i), r = tail(j+1);
							int mid = pick(2) ? tail(i+1) : head(j);
							if (l < mid && mid < r) refMoveBlock(cur, l, mid, r, temp);
						}
					}
				}
			}
		}
		// 对比当前后继和该节点能接到的最佳边；只对部分提议偏向损失大的断点。
		auto selectCut = [&](const RefCandidate& c) {
			int i = draw(n);
			if (draw(3) == 0) return i;
			auto regret = [&](int j) {
				int u = c.p[j];
				if (j+1 == n || links[u].empty()) return 0.;
				int v = c.p[j+1], w = links[u].front();
				return gain[u][w] - gain[u][v] - .002*(qsum+c.g)*(risk[u][w]-risk[u][v]);
			};
			int k = draw(n);
			return regret(k) > regret(i) ? k : i;
		};
		const auto guidedStart = stop - std::chrono::milliseconds(2330);
		for (int run = 0; Clock::now() < stop; ++run) {
			const bool guided = Clock::now() >= guidedStart;
			if (guided) {
				for (int z = 0; z < 3 && Clock::now() < stop; ++z)
					interleave(refBest, 2 + z * 3);
			}
			RefCandidate candidate = run % (guided ? 9 : 4) == 3
				? refStarts[draw(refStarts.size())] : refBest;
			refresh(candidate.p, 0, n);
			const int batch = 62 * n + 420;
			const double initialTemp = guided && run % 9 != 3
				? (run % 3 ? 0.105 : 0.164) : (run % 2 ? 0.16 : 0.28);
			for (int phase = 0; phase < 100 && Clock::now() < stop; ++phase) {
				const double temp = initialTemp * std::pow(guided ? 0.145 : 0.032, phase / 99.0) / n;
				for (int it = 0; it < batch; ++it) {
					if (guided && draw(2)) {
						int cut = selectCut(candidate);
						if (candidate.cost <= budget && draw(3) == 0) completeArc(candidate, cut, temp);
						else proposeLink(candidate, cut, temp);
						continue;
					}
					int leftLength = 1;
					if (draw(3) == 0)
						leftLength += draw(std::min(8, n - 1));
					const int gap = 1 + draw(std::min(n - leftLength,
						(draw(3) == 0 ? n : 24)));
					const int l = draw(n - leftLength - gap + 1);
					const int mid = l + ((draw(2)) ? leftLength : gap);
					refMoveBlock(candidate, l, mid, l + leftLength + gap, temp);
				}
			}
		}
		// 收尾时枚举区间旋转 B C -> C B，及两端短块互换 B C D -> D C B。
		// 每个区间只统计一次窗口余量和最早后继；块内顺序不变。
		const auto finish = stop + std::chrono::milliseconds(200);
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
		// 五个断点循环交换后继，只保留能串成一条路径的重接方案。
		const auto linkStop = std::min(stop + std::chrono::milliseconds(550),
									   Clock::now() + std::chrono::milliseconds(350));
		std::vector<int> edgeCount(stride * stride), leftRoom(stride * stride), rightRoom(stride * stride);
		std::mt19937 linkRng(31991);
		auto relink = [&](double distancePrice) {
			const auto& p = refBest.p;
			const double scale = std::max(1e-12, qsum + refBest.g);
			std::fill(edgeCount.begin(), edgeCount.end(), 0);
			for (int i = 0; i < n; ++i) {
				position[p[i]] = i;
				out[i + 1] = out[i] + a[p[i]].out;
				pin[i + 1] = pin[i] + a[p[i]].pin;
				int lo = n, hi = n;
				for (int j = i; j < n; ++j) {
					lo = std::min(lo, j + 1 - a[p[j]].left);
					hi = std::min(hi, a[p[j]].right - j - 1);
					leftRoom[i * stride + j + 1] = lo;
					rightRoom[i * stride + j + 1] = hi;
				}
			}
			// 二维前缀和：检查顺序颠倒的两个片段间是否存在依赖。
			for (const auto& [u, v] : edges) ++edgeCount[(position[u] + 1) * stride + position[v] + 1];
			for (int i = 1; i <= n; ++i) {
				int sum = 0;
				for (int j = 1; j <= n; ++j) {
					sum += edgeCount[i * stride + j];
					edgeCount[i * stride + j] = edgeCount[(i - 1) * stride + j] + sum;
				}
			}
			auto depends = [&](int l, int m, int r, int t) {
				return edgeCount[m * stride + t] - edgeCount[m * stride + r]
					 - edgeCount[l * stride + t] + edgeCount[l * stride + r] != 0;
			};
			auto arc = [&](int x, int y) {
				if (x == 0 || y == n) return 0.0;
				return gain[p[x - 1]][p[y]] - 0.002 * scale * risk[p[x - 1]][p[y]];
			};
			constexpr int width = 10;
			std::vector<std::vector<int>> options(stride);
			std::vector<double> merit(stride);
			std::vector<int> roots;
			for (int x = 0; x <= n; ++x) {
				roots.push_back(x);
				auto& row = options[x];
				for (int y = 0; y <= n; ++y) {
					join[x * stride + y] = arc(x, y) - arc(y, y);
					if (x == y || x == y + 1) continue;
					if (x && y < n) {
						const int u = p[x - 1], v = p[y];
						if (refEdge[v * n + u] || a[u].left >= a[v].right || a[u].right + 1 < a[v].left)
							continue;
					}
					merit[y] = arc(x, y) - 0.35 * arc(y, y) - distancePrice * std::abs(x - y);
					row.push_back(y);
				}
				int take = std::min(width, static_cast<int>(row.size()));
				std::partial_sort(row.begin(), row.begin() + take, row.end(),
					[&](int u, int v) { return merit[u] > merit[v]; });
				row.resize(take);
			}
			std::shuffle(roots.begin(), roots.end(), linkRng);
			std::vector<int> successor(stride), after(stride);
			std::vector<unsigned char> used(stride);
			std::array<int, 5> cuts;
			double bestDelta = 1e-9;
			std::vector<int> bestOrder;
			auto consider = [&](double benefit) {
				auto sorted = cuts;
				std::sort(sorted.begin(), sorted.end());
				for (int k = 0; k < 4; ++k) after[sorted[k]] = sorted[k + 1];
				int dest = sorted.front(), x = dest;
				long long context = out[dest], deltaCost = 0;
				std::array<int, 4> starts;
				for (int k = 0; k < 4; ++k) {
					const int l = successor[x];
					if (l == sorted.back()) return;
					const int r = after[l], shift = dest - l;
					if (shift < -leftRoom[l * stride + r] || shift > rightRoom[l * stride + r]) return;
					for (int j = 0; j < k; ++j) if (starts[j] > l && depends(l, r, starts[j], after[starts[j]]))
						return;
					starts[k] = l;
					deltaCost += (context - out[l]) * (pin[r] - pin[l]);
					context += out[r] - out[l];
					dest += r - l;
					x = r;
				}
				if (refBest.cost + deltaCost > budget) return;
				const double delta = benefit - scale * deltaCost / budget;
				if (delta <= bestDelta) return;
				bestDelta = delta;
				bestOrder = p;
				auto write = bestOrder.begin() + sorted.front();
				for (int l : starts) write = std::copy(p.begin() + l, p.begin() + after[l], write);
			};
			auto extend = [&](auto&& self, int depth, double benefit) -> void {
				const int x = cuts[depth - 1];
				if (depth == 5) {
					successor[x] = cuts[0];
					double total = benefit + join[x * stride + cuts[0]];
					if (total > bestDelta) consider(total);
					return;
				}
				for (int y : options[x]) {
					if (used[y]) continue;
					const double nextValue = benefit + join[x * stride + y];
					if (nextValue < 0) continue;
					successor[x] = y;
					cuts[depth] = y;
					used[y] = 1;
					self(self, depth + 1, nextValue);
					used[y] = 0;
				}
			};
			for (int root : roots) {
				if (Clock::now() >= linkStop) break;
				cuts[0] = root;
				used[root] = 1;
				extend(extend, 1, 0.0);
				used[root] = 0;
			}
			if (bestOrder.empty()) return false;
			auto result = evaluate(bestOrder);
			if (result.cost > budget || result.f <= refBest.f + 1e-12) return false;
			refRecord(result);
			return true;
		};
		for (int step = 0, misses = 0; misses < 3 && refBest.cost <= budget && Clock::now() < linkStop; ++step) {
			const double prices[] = {0.0, 0.45, 2.0};
			if (relink(prices[step % 3])) misses = 0;
			else ++misses;
		}
		// 把某个区间的相邻连接断开，再以一个奇数长度的环轮换后继。
		// 环闭合后检查连通、窗口和依赖；整数成本按各段的新前缀长度计算。
		if (refBest.cost <= budget) {
			const auto endAt = std::min(stop + std::chrono::milliseconds(930),
										Clock::now() + std::chrono::milliseconds(1260));
			constexpr int depth = 9, width = 11;
			unsigned state = 129733;
			auto pick = [&](int limit) {
				state ^= state << 13; state ^= state >> 17; state ^= state << 5;
				return int((std::uint64_t(state) * limit) >> 32);
			};
			const int side = n + 1;
			std::vector<int> pref(side * side), lo(side * side), hi(side * side);
			std::vector<double> arc(side * side), key(side);
			std::vector<int> root(side), indices(side), succ(side), right(side), deg(side), used(side);
			std::vector<std::array<int, width>> options(side);
			std::vector<long long> prefOut(side), prefPin(side);
			std::vector<int> proposal(n);
			int chain[depth], boundary[depth], order[depth];
			RefCandidate walk = refBest;
			for (int sweep = 0; Clock::now() < endAt; ++sweep) {
				if (sweep % 32 == 0) walk = refBest;
				const auto& p = walk.p;
				const double scale = std::max(1., qsum + walk.g);
				const int span = std::min(n, sweep % 10 == 0 ? n : 12 + pick(1 << (4 + pick(5))));
				const int L = pick(n - span + 1), R = L + span;
				for (int i = 0; i < n; ++i) position[p[i]] = i;
				prefOut[L] = prefPin[L] = 0;
				for (int i = L; i < R; ++i) {
					prefOut[i + 1] = prefOut[i] + a[p[i]].out;
					prefPin[i + 1] = prefPin[i] + a[p[i]].pin;
					int aMin = n, bMin = n;
					for (int j = i; j < R; ++j) {
						aMin = std::min(aMin, j + 1 - a[p[j]].left);
						bMin = std::min(bMin, a[p[j]].right - j - 1);
						lo[i * side + j + 1] = aMin;
						hi[i * side + j + 1] = bMin;
					}
				}
				for (int i = L; i <= R; ++i)
					std::fill(pref.begin() + i * side + L, pref.begin() + i * side + R + 1, 0);
				for (int i = L; i < R; ++i) {
					for (int v : next[p[i]]) if (position[v] >= L && position[v] < R)
						++pref[(i + 1) * side + position[v] + 1];
					int sum = 0;
					for (int j = L + 1; j <= R; ++j) {
						sum += pref[(i + 1) * side + j];
						pref[(i + 1) * side + j] = sum + pref[i * side + j];
					}
				}
				auto edge = [&](int x, int y) {
					if (x == 0 || y == n) return 0.;
					return gain[p[x - 1]][p[y]] - .002 * scale * risk[p[x - 1]][p[y]];
				};
				const double distance[] = {0., .3, 1.3, 3., .08};
				const double price = distance[pick(5)];
				const double weight = .08 + .13 * pick(8);
				for (int x = L; x <= R; ++x) {
					root[x] = x;
					int count = 0;
					for (int y = L; y <= R; ++y) {
						double value = edge(x, y), loss = edge(y, y);
						arc[x * side + y] = value - loss;
						if (x == y || x == y + 1) continue;
						if (x && y < n) {
							const Agent& u = a[p[x - 1]];
							const Agent& v = a[p[y]];
							if (u.left >= v.right || u.right + 1 < v.left) continue;
							if (x > y && pref[(y + 1) * side + x] - pref[y * side + x]
								- pref[(y + 1) * side + x - 1] + pref[y * side + x - 1]) continue;
						}
						indices[count++] = y;
						key[y] = value - weight * loss - price * std::abs(x - y);
					}
					deg[x] = std::min(width, count);
					std::partial_sort(indices.begin(), indices.begin() + deg[x], indices.begin() + count,
									  [&](int a, int b) { return key[a] > key[b]; });
					std::copy_n(indices.begin(), deg[x], options[x].begin());
					std::swap(root[x], root[L + pick(x - L + 1)]);
				}
				const double heat = sweep % 32 < 7 ? (sweep % 3 + 1) * 3. : 0.;
				double bestGain = -heat;
				bool found = false;
				auto close = [&](int len, double value) {
					for (int i = 0; i < len; ++i) {
						int k = i;
						while (k && boundary[k - 1] > chain[i]) {
							boundary[k] = boundary[k - 1];
							--k;
						}
						boundary[k] = chain[i];
					}
					for (int i = 1; i < len; ++i) right[boundary[i - 1]] = boundary[i];
					int dest = boundary[0], x = dest;
					long long context = prefOut[x], dc = 0;
					for (int i = 0; i < len - 1; ++i) {
						int l = succ[x];
						if (l == boundary[len - 1]) return;
						int r = right[l], shift = dest - l;
						if (shift < -lo[l * side + r] || shift > hi[l * side + r]) return;
						for (int j = 0; j < i; ++j) if (order[j] > l) {
							int s = order[j], t = right[s];
							if (pref[r * side + t] - pref[r * side + s] != pref[l * side + t] - pref[l * side + s]) return;
						}
						order[i] = l;
						dc += (context - prefOut[l]) * (prefPin[r] - prefPin[l]);
						context += prefOut[r] - prefOut[l];
						dest += r - l;
						x = r;
					}
					if (walk.cost + dc > budget) return;
					const double merit = value - scale * (double(dc) / budget);
					if (merit <= bestGain) return;
					bestGain = merit;
					proposal = p;
					auto cursor = proposal.begin() + boundary[0];
					for (int j = 0; j < len - 1; ++j) {
						int l = order[j];
						cursor = std::copy(p.begin() + l, p.begin() + right[l], cursor);
					}
					found = true;
				};
				const double slack = 1. + pick(10) * 1.4;
				const int maxDepth = sweep % 4 == 0 ? 9 : 7;
				int visit = 0, limit = 36 * span + 400;
				int branchCap = 0;
				auto grow = [&](auto&& self, int len, double score) -> void {
					const int x = chain[len - 1];
					if (len >= 3 && (len & 1)) {
						succ[x] = chain[0];
						const double total = score + arc[x * side + chain[0]];
						if (total > bestGain - 8.) close(len, total);
					}
					if (len == maxDepth || ++visit >= branchCap) return;
					if (len >= 3 && score < -slack * .65) return;
					int count = std::min(deg[x], len <= 2 ? width : len < 5 ? 6 : 4);
					for (int j = 0; j < count && visit < branchCap; ++j) {
						const int y = options[x][j];
						if (used[y]) continue;
						const double updated = score + arc[x * side + y];
						if (updated < -slack) continue;
						used[y] = 1;
						chain[len] = succ[x] = y;
						self(self, len + 1, updated);
						used[y] = 0;
					}
				};
				for (int i = L; i <= R && visit < limit; ++i) {
					int x = root[i];
					branchCap = std::min(limit, visit + (maxDepth == 9 ? 1300 : 420));
					used[x] = 1; chain[0] = x;
					grow(grow, 1, 0.);
					used[x] = 0;
					if (bestGain > 4. || ((i-L) % 16 == 0 && Clock::now() >= endAt)) break;
				}
				if (!found) continue;
				auto candidate = evaluate(proposal);
				if (candidate.cost > budget || candidate.f < walk.f - heat / scale) continue;
				if (candidate.f > refBest.f - 20. / scale) {
					walk = candidate;
					refRecord(candidate);
				}
			}
		}

		for (int u : refBest.p) std::cout << u + 1 << ' ';
		std::cout << '\n';
		return 0;
	}

	for (const auto& [startValue, startOrder] : rankedStarts) {
	  if (Clock::now() >= stop) break;
	  (void)startValue;
	  current = startOrder;
	  refresh();
	  long long currentCost;
	  double currentGain = 0, currentRisk = 0;
	  {
		  long long ctx = initial; currentCost = 0;
		  for (int k = 0; k < n; ++k) {
			  int u = current[k]; currentCost += a[u].pin * ctx + a[u].pout * a[u].out; ctx += a[u].out;
			  if (k + 1 < n) currentGain += gain[u][current[k + 1]], currentRisk += risk[u][current[k + 1]];
		  }
	  }
	  if (currentCost <= budget) {
		  double value = objective(currentCost, currentGain, currentRisk);
		  if (value > bestValue) bestValue = value, best = current;
	  }
	  for (int it = 0; it < iterations && Clock::now() < stop; ++it) {
		int from = std::uniform_int_distribution<int>(0, n - 1)(rng);
		int to = std::uniform_int_distribution<int>(0, n - 1)(rng);
		Move mv;
		if (!getMove(from, to, mv)) continue;
		long long nextCost = currentCost + mv.cost;
		if (nextCost < cheapestCost) {
			std::vector<int> candidate = current;
			int x = candidate[from]; candidate.erase(candidate.begin() + from); candidate.insert(candidate.begin() + to, x);
			cheapestCost = nextCost; cheapest = candidate;
		}
		bool feasible = currentCost <= budget;
		if (feasible && nextCost > budget) continue;
		double oldQuality = qsum + currentGain;
		double newQuality = oldQuality + mv.gain;
		double delta;
		if (qsum + 100.0 * (n - 1) == 0) delta = -static_cast<double>(mv.cost) / budget - 0.002 * mv.risk;
		else if (oldQuality <= 0 && newQuality > 0) delta = 1e100;
		else if (newQuality <= 0 && oldQuality > 0) delta = -1e100;
		else if (oldQuality <= 0) delta = -static_cast<double>(mv.cost) / budget - 0.002 * mv.risk;
		else delta = std::log(newQuality / oldQuality) - static_cast<double>(mv.cost) / budget - 0.002 * mv.risk;
		double temperature = feasible ? 0.002 * (1.0 - static_cast<double>(it) / iterations) + 0.00005 : 0.01;
		bool accept = delta >= 0 || std::uniform_real_distribution<double>(0, 1)(rng) < std::exp(std::max(-80.0, delta / temperature));
		if (!feasible && nextCost > budget && mv.cost >= 0) accept = false;
		if (!accept) continue;
		int x = current[from];
		current.erase(current.begin() + from);
		current.insert(current.begin() + to, x);
		refresh();
		currentCost = nextCost; currentGain += mv.gain; currentRisk += mv.risk;
		if (currentCost <= budget) {
			double value = objective(currentCost, currentGain, currentRisk);
			if (value > bestValue) bestValue = value, best = current;
		}
	  }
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
				bestValue = currentValue;
				best = currentBest;
			}
		}
	}
	if (best.empty()) best = cheapest;
	for (int u : best) std::cout << u + 1 << ' ';
	std::cout << '\n';
}
