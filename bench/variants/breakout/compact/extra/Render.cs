namespace PhrasePack
{
    public sealed partial class Grammar
    {
        const string Letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
        readonly Dictionary<int, string> names = new Dictionary<int, string>();

        static readonly Dictionary<string, string> Hints = new Dictionary<string, string>
        {
            ["int"]="I", ["double"]="B", ["const"]="C", ["auto"]="A", ["return"]="RT", ["continue"]="NX",
            ["out"]="o", ["pin"]="P", ["draw"]="X", ["candidate"]="CA", ["position"]="PS", ["pos"]="PO",
            ["mid"]="MD", ["len"]="LN", ["score"]="SC", ["order"]="OD", ["width"]="WD", ["row"]="RW",
            ["begin"]="BE", ["end"]="EN", ["begin()"]="BG", ["end()"]="ED", ["size()"]="SZ", ["empty()"]="EM",
            ["push_back"]="PB", ["emplace_back"]="EP", ["static_cast"]="AS", ["static_cast<int>"]="AI",
            ["std::"]="S", ["std::min"]="MN", ["std::max"]="MX", ["std::swap"]="SW", ["std::vector"]="VC",
            ["std::vector<int>"]="VI", ["std::vector<double>"]="VD", ["std::vector<longlong>"]="VL",
            ["constint"]="CI", ["constdouble"]="CD", ["constauto"]="CA", ["constauto&"]="CR",
            ["longlong"]="LL", ["refBest"]="RB", ["RefCandidate"]="RC", ["budget"]="BU", ["cost"]="CT",
            ["risk"]="RK", ["gain"]="GN", ["gaps"]="GP", ["struct"]="ST", ["bool"]="BL"
        };

        string Expansion(int id)
        {
            var s = new StringBuilder();
            foreach (int part in rules[id - plainCount])
                s.Append(part >= plainCount ? Expansion(part) : token[part]);
            return s.ToString();
        }

        static string Suggest(string phrase)
        {
            if (Hints.TryGetValue(phrase, out string shortName)) return shortName;
            string key = new string(phrase.Where(char.IsAsciiLetter).ToArray());
            if (key.StartsWith("forint", StringComparison.Ordinal) && key.Length > 6)
                return "F" + char.ToUpperInvariant(key[6]);
            if (key.Length < 2) return "";
            char next = key.Skip(1).FirstOrDefault(char.IsAsciiLetterUpper);
            return new string(new[] { key[0], next != 0 ? next : key[1] }).ToUpperInvariant();
        }

        // 单字母优先留给实际引用次数最多的规则。双字母尽量取原词组的首字母或前缀。
        void NameRules()
        {
            int[] freq = new int[token.Count];
            foreach (int x in body) ++freq[x];
            for (int i = token.Count - 1; i >= plainCount; --i)
                if (freq[i] > 0) foreach (int x in rules[i - plainCount]) ++freq[x];
            var busy = new HashSet<string>(used, StringComparer.Ordinal);
            // 字面量前的 u、U、L、R 可能变成前缀而非宏名。
            var singles = Letters.Select(c => c.ToString()).Where(x => !busy.Contains(x) && !"uULR".Contains(x)).ToList();
            var pairs = (from a in Letters from b in Letters select a.ToString() + b).GetEnumerator();
            names.Clear();
            var live = Enumerable.Range(plainCount, rules.Count).Where(i => freq[i] > 0)
                .OrderByDescending(i => freq[i]).ToArray();
            var hints = live.ToDictionary(i => i, i => Suggest(Expansion(i)));
            var saved = hints.Values.Where(singles.Contains).ToHashSet();
            foreach (int id in live.OrderByDescending(i => saved.Contains(hints[i])))
            {
                string key = hints[id];
                string shortName;
                if (singles.Count != 0 && key != "RT" && key != "NX")
                {
                    shortName = singles.FirstOrDefault(x => key.StartsWith(x, StringComparison.Ordinal)) ?? singles[0];
                    singles.Remove(shortName);
                }
                else
                {
                    string initial = key.Length == 2 ? key : "";
                    string[] options = { initial, initial.ToLowerInvariant() };
                    shortName = options.FirstOrDefault(x => x != "" && !busy.Contains(x));
                    while (shortName == null)
                    {
                        if (!pairs.MoveNext()) throw new InvalidOperationException("两字母短名用尽。");
                        if (!busy.Contains(pairs.Current)) shortName = pairs.Current;
                    }
                }
                busy.Add(shortName);
                token[id] = names[id] = shortName;
            }
        }

        int LengthOf(IList<int> seq)
        {
            int cost = 0, prev = -1;
            foreach (int x in seq)
            {
                cost += Width(x) + Space(prev, x);
                prev = x;
            }
            return cost;
        }

        // 合成长词组后，早先的一些缩写可能已不划算。计入相邻空格和宏定义本身再判断。
        bool Prune()
        {
            var savings = new int[token.Count];
            var costs = new int[token.Count];
            foreach (int id in names.Keys)
            {
                costs[id] = LengthOf(rules[id - plainCount]);
                savings[id] = -10 - costs[id] - Width(id);
            }
            void Count(IList<int> seq)
            {
                for (int i = 0; i < seq.Count; ++i)
                {
                    int id = seq[i];
                    if (id < plainCount) continue;
                    var parts = rules[id - plainCount];
                    int l = i == 0 ? -1 : seq[i - 1], r = i + 1 == seq.Count ? -1 : seq[i + 1];
                    savings[id] += costs[id] - Width(id) + Space(l, parts[0]) - Space(l, id)
                        + Space(parts[parts.Length - 1], r) - Space(id, r);
                }
            }
            Count(body);
            foreach (int id in names.Keys) Count(rules[id - plainCount]);
            var drop = names.Keys.Where(id => savings[id] <= 0).ToHashSet();
            if (drop.Count == 0) return false;
            List<int> Expand(IEnumerable<int> seq)
            {
                var output = new List<int>();
                foreach (int x in seq)
                    if (drop.Contains(x)) output.AddRange(rules[x - plainCount]);
                    else output.Add(x);
                return output;
            }
            for (int i = 0; i < rules.Count; ++i) rules[i] = Expand(rules[i]).ToArray();
            body = Expand(body);
            return true;
        }

        string Print(IList<int> words, bool wrap)
        {
            var output = new StringBuilder();
            int previous = -1, column = 0, parens = 0;
            foreach (int part in words)
            {
                string word = token[part];
                if (word[0] == '#')
                {
                    if (column > 0) output.Append('\n');
                    output.Append(word).Append('\n');
                    previous = -1;
                    column = 0;
                    continue;
                }
                if (wrap && previous >= 0 && (column >= 184 ||
                    (parens == 0 && (token[previous] == ";" || (token[previous] == "}" && IsWord(word))))))
                {
                    output.Append('\n');
                    column = 0;
                }
                else if (Space(previous, part) != 0)
                {
                    output.Append(' ');
                    ++column;
                }
                if (word == "(") ++parens;
                if (word == ")") --parens;
                output.Append(word);
                column += word.Length;
                previous = part;
            }
            return output.ToString();
        }

        public int Count => names.Count;

        // 流式比较两个完整翻译单元，包含系统头文件，不对相同前缀做假设。
        public static void Verify(Regex lexer, string before, string after, string standard)
        {
            static Match Next(Match m)
            {
                while (m.Success && m.Groups["skip"].Success) m = m.NextMatch();
                if (m.Success && m.Groups["bad"].Success)
                    throw new InvalidOperationException($"预处理结果含有不支持的词元，偏移 {m.Index}：{m.Value}");
                return m;
            }
            var a = Next(lexer.Match(before));
            var b = Next(lexer.Match(after));
            for (int i = 1; a.Success || b.Success; ++i)
            {
                if (!a.Success || !b.Success || !a.ValueSpan.SequenceEqual(b.ValueSpan))
                    throw new InvalidOperationException($"{standard} 预处理后第 {i} 个词元不同：{a.Value} → {b.Value}");
                a = Next(a.NextMatch());
                b = Next(b.NextMatch());
            }
        }

        public string Pack(int includes)
        {
            Abbreviate();
            while (Combine()) { }
            do { NameRules(); } while (Prune());
            var text = new StringBuilder(Print(body.GetRange(0, includes), false));
            for (int i = 0; i < rules.Count; ++i)
                if (names.TryGetValue(i + plainCount, out var name))
                    text.Append("#define ").Append(name).Append(' ').Append(Print(rules[i], false)).Append('\n');
            text.Append(Print(body.GetRange(includes, body.Count - includes), true)).Append('\n');
            return text.ToString();
        }
    }
}
