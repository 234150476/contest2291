using System;
using System.Collections.Generic;
using System.Text;
using System.Text.RegularExpressions;

namespace TightPack
{
    public static class Layout
    {
        // 合并相邻的短语句，保持预处理指令和多行字面量逐字不变。
        public static string Fold(string text, string headers, int width)
        {
            if (text.Contains("R\"")) return text;
            var controls = new HashSet<string>(new[] {"if","for","while","else"}, StringComparer.Ordinal);
            foreach (Match m in Regex.Matches(headers + text, @"(?m)^#define (\w+)(?:\([^)]+\))? (\w+)"))
                if (controls.Contains(m.Groups[2].Value)) controls.Add(m.Groups[1].Value);
            var output = new StringBuilder();
            int column = 0;
            bool control = false;
            foreach (string line in text.Split('\n'))
            {
                if (line.Length == 0) continue;
                if (line[0]=='#')
                {
                    if (column!=0) output.Append('\n');
                    output.Append(line).Append('\n');
                    column=0;
                    control=false;
                    continue;
                }
                bool branch=controls.Contains(Regex.Match(line,@"^\w+").Value);
                bool close=line[0]=='}';
                if (column>0 && (column+line.Length>width || (control && !close)))
                {
                    output.Append('\n');
                    column=0;
                }
                if (column==0) control=branch;
                output.Append(line);
                column+=line.Length;
                if (close) control=false;
            }
            return output.Append('\n').ToString();
        }
    }
}
