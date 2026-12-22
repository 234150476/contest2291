using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;

namespace PhrasePack
{
    // 每条规则仅引用已建立的规则，因此宏展开关系始终无环。
    public sealed partial class Grammar
    {
        const int MinGain = 6;
        readonly Regex lexer;
        readonly List<string> token = new List<string>();
        readonly List<int[]> rules = new List<int[]>();
        readonly Dictionary<(int, int), int> separators = new Dictionary<(int, int), int>();
        readonly HashSet<string> used = new HashSet<string>(StringComparer.Ordinal);
        readonly int plainCount;
        readonly List<int> source;
        List<int> body;

        public Grammar(Regex pattern, IList<string> words, IEnumerable<string> reserved)
        {
            lexer = pattern;
            used.UnionWith(reserved);
            used.UnionWith(new[] { "if", "do", "or", "uR", "UR", "LR" });
            var ids = new Dictionary<string, int>(StringComparer.Ordinal);
            source = new List<int>(words.Count);
            foreach (var word in words)
            {
                if (!ids.TryGetValue(word, out int id))
                {
                    id = token.Count;
                    token.Add(word);
                    ids.Add(word, id);
                    used.Add(word);
                }
                source.Add(id);
            }
            plainCount = token.Count;
            body = new List<int>(source);
        }

        // 宏名都以英文字母开头。用固定的词元测试其与相邻词元之间是否需要空格。
        int Space(int x, int y)
        {
            if (x < 0 || y < 0) return 0;
            x = Math.Min(x, plainCount);
            y = Math.Min(y, plainCount);
            if (separators.TryGetValue((x, y), out int s)) return s;
            string a = x == plainCount ? "Ab" : token[x], b = y == plainCount ? "Ab" : token[y];
            s = (a == "." && b == ".") || (a == "/" && b[0] == '*') ||
                (a == "<" && b[0] == ':') || lexer.Match(a + b).Length != a.Length ? 1 : 0;
            separators.Add((x, y), s);
            return s;
        }

        int Width(int id) => id < plainCount ? Encoding.UTF8.GetByteCount(token[id]) : token[id].Length;

        int AddRule(int[] words)
        {
            int id = token.Count;
            rules.Add(words);
            token.Add("Ab");
            return id;
        }

        static bool IsWord(string s) => (s[0] == '_' || char.IsAsciiLetter(s[0])) &&
            s.All(c => c == '_' || char.IsAsciiLetterOrDigit(c));

        // 先压缩单个标识符，让后续长词组的成本包含可用的短名。
        void Abbreviate()
        {
            var map = new Dictionary<int, int>();
            foreach (var group in source.GroupBy(i => i).OrderByDescending(g => g.Count()))
            {
                int id = group.Key, length = Width(id);
                if (length < 3 || !IsWord(token[id]) || token[id] == "for" || token[id] == "else") continue;
                if ((length - 2) * group.Count() <= length + 12 + MinGain) continue;
                map.Add(id, AddRule(new[] { id }));
            }
            for (int i = 0; i < body.Count; i++)
                if (map.TryGetValue(body[i], out int alias)) body[i] = alias;
        }

        sealed class Pattern
        {
            public readonly List<int> Starts = new List<int>();
            public int Length, Bytes, Saving;
        }

        bool IsPhrase(int from, int to, int[] opens, int[] ends)
        {
            string first = token[body[from]], last = token[body[to - 1]];
            if (!(IsWord(first) || first == "." || first == "(" || first == "[" || first == "!")) return false;
            if (!(IsWord(last) || char.IsAsciiDigit(last[0]) || last == ")" || last == "]" ||
                last == ">" || last == "&" || last == "::")) return false;
            int depth = 0, angle = 0;
            for (int j = from; j < to; ++j)
            {
                int id = body[j];
                string word = token[id];
                if (id >= plainCount && rules[id - plainCount].Length == 1)
                    word = token[rules[id - plainCount][0]];
                if (ends[j] > to || (opens[j] != 0 && opens[j] <= from)) return false;
                if (word == "{" || word == "}" || word == "if" || word == "else" || word == "while" ||
                    word == "return" || word == "continue" || word == "break") return false;
                if (word == "for" && (j != from || ends[j + 1] != to)) return false;
                if (depth == 0 && (word == ";" || word == "," || word == "?" || word == ":")) return false;
                if (depth == 0 && word == "<") ++angle;
                if (depth == 0 && word == ">" && --angle < 0) return false;
                if (word == "(") ++depth;
                if (word == ")") --depth;
            }
            return angle == 0;
        }

        // 按词元长度逐层延长重复片段。下层键为上层编号与下一个完整词元，无哈希碰撞误配。
        List<Pattern> FindPatterns()
        {
            int n = body.Count;
            var groups = new List<Pattern>();
            var prefix = new int[n + 1];
            var opens = new int[n];
            var ends = new int[n];
            var stack = new Stack<int>();
            for (int i = 0; i < n; ++i)
            {
                string word = token[body[i]];
                if (word == "(" || word == "[" || word == "{") stack.Push(i);
                if (word == ")" || word == "]" || word == "}")
                {
                    int j = stack.Pop();
                    ends[j] = i + 1;
                    opens[i] = j + 1;
                }
                prefix[i + 1] = prefix[i] + Width(body[i]) + Space(i > 0 ? body[i - 1] : -1, body[i]);
            }
            var active = new List<Pattern> { new Pattern() };
            for (int i = 0; i < n; ++i)
                if (!token[body[i]].StartsWith("#", StringComparison.Ordinal)) active[0].Starts.Add(i);
            for (int size = 1; size <= 36 && active.Count != 0; ++size)
            {
                var next = new List<Pattern>();
                foreach (var parent in active)
                {
                    var children = new Dictionary<int, Pattern>();
                    foreach (int start in parent.Starts)
                    {
                        int last = start + size - 1;
                        if (last >= n || token[body[last]][0] == '#') continue;
                        if (!children.TryGetValue(body[last], out var child))
                        {
                            child = new Pattern { Length = size };
                            children.Add(body[last], child);
                        }
                        child.Starts.Add(start);
                    }
                    foreach (var child in children.Values)
                    {
                        if (child.Starts.Count < 2) continue;
                        next.Add(child);
                        if (size == 1) continue;
                        int from = child.Starts[0], to = from + size;
                        int bytes = prefix[to] - prefix[from] - Space(from == 0 ? -1 : body[from - 1], body[from]);
                        if ((bytes - 2) * child.Starts.Count <= bytes + 12) continue;
                        if (!IsPhrase(from, to, opens, ends)) continue;
                        child.Bytes = bytes;
                        child.Saving = Score(child, null);
                        if (child.Saving > 0) groups.Add(child);
                    }
                }
                active = next;
            }
            return groups;
        }

        int Score(Pattern p, int[] chosen)
        {
            int end = -1, saving = -12 - p.Bytes;
            foreach (int start in p.Starts)
            {
                if (start <= end || chosen != null && Blocked(chosen, start, p.Length)) continue;
                int left = start > 0 ? body[start - 1] : -1;
                end = start + p.Length - 1;
                int right = end + 1 < body.Count ? body[end + 1] : -1;
                saving += p.Bytes - 2 + Space(left, body[start]) + Space(body[end], right)
                    - Space(left, plainCount) - Space(plainCount, right);
            }
            return saving;
        }

        static bool Blocked(int[] chosen, int start, int length)
        {
            for (int j = start; j < start + length; ++j) if (chosen[j] != 0) return true;
            return false;
        }

        bool Combine()
        {
            var candidates = FindPatterns().OrderByDescending(p => p.Saving);
            int[] chosen = new int[body.Count];
            int count = 0;
            foreach (var p in candidates)
            {
                if (Score(p, chosen) < Math.Max(MinGain, p.Saving / 2)) continue;
                int id = AddRule(body.GetRange(p.Starts[0], p.Length).ToArray());
                foreach (int at in p.Starts)
                    if (!Blocked(chosen, at, p.Length)) Array.Fill(chosen, id, at, p.Length);
                if (++count >= 48) break;
            }
            if (count == 0) return false;
            var result = new List<int>(body.Count);
            for (int i = 0; i < body.Count;)
            {
                int id = chosen[i];
                if (id == 0) result.Add(body[i++]);
                else
                {
                    result.Add(id);
                    i += rules[id - plainCount].Length;
                }
            }
            body = result;
            return true;
        }
    }
}
