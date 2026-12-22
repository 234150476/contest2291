using System;
using System.Collections.Generic;
using System.Linq;
using System.Text.RegularExpressions;

namespace TightPack
{
    // 只替换形状完全一致的循环头和提前退出语句。宏体不额外添加括号或分号。
    public sealed class Headers
    {
        const int MinUses = 10;
        sealed class Rule
        {
            public string Name, Definition;
            public string[] Parameters, Template;
            public int Uses;
        }

        readonly List<string> source;
        readonly Regex lexer;
        readonly HashSet<string> reserved;
        readonly Dictionary<string, Rule> byForm = new();
        readonly Dictionary<string, Rule> byName = new();
        readonly int[] end;
        public readonly List<string> Words = new();

        public Headers(Regex lexer, List<string> source, HashSet<string> reserved)
        {
            this.lexer = lexer;
            this.source = source;
            this.reserved = new HashSet<string>(reserved, StringComparer.Ordinal);
            this.reserved.UnionWith(source);
            end = Closing(source);
            Add("zero", "FZ ZF", "i,b", "for(int i=0;i<b;++i)");
            Add("up", "FR UP", "i,a,b", "for(int i=a;i<b;++i)");
            Add("to", "TO LE", "i,a,b", "for(int i=a;i<=b;++i)");
            Add("down", "DN RV", "i,a,b", "for(int i=a;i>=b;--i)");
            Add("in", "IN EI", "i,r", "for(int i:r)");
            Add("skip", "SK NX", "c", "if(c)continue");
            Add("exit", "EX RV", "c", "if(c)return");
            Add("fail", "RF FL", "c", "if(c)return false");
            Add("break", "BK BR", "c", "if(c)break");
            Add("range", "AL RG", "x", "x.begin(),x.end()");

            // 首遍统计，罕见模板不值得引入额外定义。
            Transform(false);
            Transform(true);
            VerifyExpansion();
        }

        void Add(string key, string choices, string parameters, string template)
        {
            var name = choices.Split(' ').FirstOrDefault(n => reserved.Add(n));
            if (name == null) return;
            var rule = new Rule {
                Name=name, Parameters=parameters.Split(','), Template=Lex(template),
                Definition=$"#define {name}({parameters}) {template}"
            };
            byForm.Add(key,rule);
            byName.Add(name,rule);
        }

        string[] Lex(string s) => lexer.Matches(s).Cast<Match>()
            .Where(m => !m.Groups["skip"].Success).Select(m => m.Value).ToArray();

        static int[] Closing(List<string> words)
        {
            var closes = new int[words.Count];
            var opens = new Stack<int>();
            for (int i=0; i<words.Count; ++i)
            {
                if (words[i]=="(") opens.Push(i);
                if (words[i]==")") closes[opens.Pop()]=i;
            }
            if (opens.Count != 0) throw new ArgumentException("括号未闭合。");
            return closes;
        }

        bool Emit(bool write, string form, params (int a,int b)[] args)
        {
            if (!byForm.TryGetValue(form, out var rule)) return false;
            foreach (var (a,b) in args)
            {
                if (a>=b) return false;
                for (int i=a; i<b; ++i)
                {
                    // 预处理器只据圆括号判断逗号是否分隔实参。
                    if (source[i]=="," || source[i].StartsWith('#')) return false;
                    if (source[i]=="(")
                    {
                        if (end[i]>=b) return false;
                        i=end[i];
                    }
                    else if (source[i]==")") return false;
                }
            }
            if (!write) { ++rule.Uses; return true; }
            if (rule.Uses<MinUses) return false;
            Words.Add(rule.Name);
            Words.Add("(");
            foreach (var (a,b) in args)
            {
                Words.AddRange(source.GetRange(a,b-a));
                Words.Add(",");
            }
            Words[^1]=")";
            return true;
        }

        bool Loop(bool write, int left, int right)
        {
            int v=left+2;
            if (right<=v+2 || source[left+1]!="int" || !char.IsAsciiLetter(source[v][0])) return false;
            if (source[v+1]==":") return Emit(write,"in",(v,v+1),(v+2,right));
            if (source[v+1]!="=" || source[right-3]!=";" || source[right-1]!=source[v]) return false;
            int sep=source.IndexOf(";",v+2,right-v-2);
            if (sep<0 || sep+3>=right-3 || source[sep+1]!=source[v]) return false;
            string form=(source[sep+2],source[right-2]) switch {
                ("<","++") => "up", ("<=","++") => "to", (">=","--") => "down", _ => ""
            };
            if (form=="up" && sep==v+3 && source[v+2]=="0" &&
                Emit(write,"zero",(v,v+1),(sep+3,right-3))) return true;
            return Emit(write,form,(v,v+1),(v+2,sep),(sep+3,right-3));
        }

        bool Iterators(int i)
        {
            return i+10<source.Count && source[i+1]=="." && source[i+2]=="begin" &&
                source[i+3]=="(" && source[i+4]==")" && source[i+5]=="," && source[i+6]==source[i] &&
                source[i+7]=="." && source[i+8]=="end" && source[i+9]=="(" && source[i+10]==")";
        }

        void Transform(bool write)
        {
            for (int i=0; i<source.Count; ++i)
            {
                if (Iterators(i) && Emit(write,"range",(i,i+1))) { i+=10; continue; }
                if (i+1<source.Count && source[i+1]=="(")
                {
                    int last=end[i+1];
                    if (source[i]=="for" && Loop(write,i+1,last)) { i=last; continue; }
                    if (source[i]=="if" && last+2<source.Count)
                    {
                        string form=source[last+1] switch {
                            "continue" => "skip", "break" => "break",
                            "return" when source[last+2]=="false" && last+3<source.Count && source[last+3]==";" => "fail",
                            "return" when source[last+2]==";" => "exit", _ => ""
                        };
                        if (Emit(write,form,(i+2,last))) { i=last+(form=="fail" ? 2 : 1); continue; }
                    }
                }
                if (write) Words.Add(source[i]);
            }
        }

        public string Definitions => string.Concat(byName.Values.Where(r=>r.Uses>=MinUses).Select(r=>r.Definition+"\n"));

        // 从实际生成的调用重新取实参，再代回各词元；不依赖替换时的位置记录。
        void VerifyExpansion()
        {
            var expanded = new List<string>(source.Count);
            int[] closes = Closing(Words);
            for (int i=0; i<Words.Count; ++i)
            {
                if (!byName.TryGetValue(Words[i], out var rule)) { expanded.Add(Words[i]); continue; }
                int last=closes[i+1], from=i+2;
                var args = new List<List<string>>();
                for (int j=from; j<=last; ++j)
                {
                    if (Words[j]=="(") j=closes[j];
                    else if (j==last || Words[j]==",")
                    {
                        args.Add(Words.GetRange(from,j-from));
                        from=j+1;
                    }
                }
                if (args.Count!=rule.Parameters.Length) throw new ArgumentException($"宏 {rule.Name} 参数数量错误。");
                foreach (string part in rule.Template)
                {
                    int index=Array.IndexOf(rule.Parameters,part);
                    if (index<0) expanded.Add(part);
                    else expanded.AddRange(args[index]);
                }
                i=last;
            }
            if (!expanded.SequenceEqual(source)) throw new ArgumentException("参数宏展开与输入词元不一致。");
        }
    }
}
