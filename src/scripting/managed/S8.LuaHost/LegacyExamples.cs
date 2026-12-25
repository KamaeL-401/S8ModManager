using System.Text.RegularExpressions;

namespace S8.LuaHost;

internal static class LegacyExamples
{
    // 0.0.3 설치본에는 예제 뒤에 사용자가 작성한 코드가 함께 있을 수 있다.
    // 파일은 그대로 두고 예제 원문과 같은 등록문만 제외한다. 공통 함수와 수정한 효과는 남긴다.
    internal static string UserSource(string source)
    {
        if (!source.Contains("-- Lua 기재 효과 모드.", StringComparison.Ordinal)) return source;

        using var reader =
            new StreamReader(typeof(LegacyExamples).Assembly.GetManifestResourceStream("LegacyExamples.md")!);
        string examples = reader.ReadToEnd().ReplaceLineEndings("\n");
        source = source.ReplaceLineEndings("\n");

        foreach (Match block in Regex.Matches(examples, @"(?ms)^effect "".*?^\}$|^for _, .*?^end$"))
        {
            int start = source.IndexOf(block.Value, StringComparison.Ordinal);
            if (start < 0 || start > 0 && source[start - 1] != '\n') continue;

            int end = start + block.Length;
            if (end < source.Length && source[end] != '\n') continue;

            source = source[..start] + new string('\n', block.Value.Count(c => c == '\n')) + source[end..];
        }

        return source;
    }
}
