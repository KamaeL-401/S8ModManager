using System.Reflection;
using System.Text;

// docs/Mod_API_23.md 의 「관리 코드 형식과 구성원 전체 목록」에 들어가는 형식별 목록을 S8.Scripting.dll 에서 뽑는다.
// 쓰는 법: dotnet run --project tools/api-doc -- out/x64/Release/scripts/S8.Scripting.dll > 목록.md
// 문서의 나머지(설명 글, 사건 표, 연산 표)는 손으로 쓴 것이라 이 도구가 만들지 않는다.

const BindingFlags Declared =
    BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Instance | BindingFlags.Static |
                              BindingFlags.DeclaredOnly;

var assembly = Assembly.LoadFrom(Path.GetFullPath(args[0]));
var nullability = new NullabilityInfoContext();
var output = new StringBuilder();

foreach (var type in assembly.GetExportedTypes().OrderBy(Heading, StringComparer.Ordinal))
{
    output.Append("### `").Append(Heading(type)).Append("`\n\n");
    if (type.IsEnum)
    {
        output.Append(string.Join(", ", Enum.GetNames(type).Zip(Enum.GetValuesAsUnderlyingType(type).Cast<object>())
            .Select(pair => $"`{pair.First} = {pair.Second}`"))).Append("\n\n");
        continue;
    }

    var bases = new List<Type>();
    if (type.BaseType is { } parent && parent != typeof(object) && parent != typeof(ValueType) &&
        parent != typeof(MulticastDelegate) && parent.Assembly == assembly)
        bases.Add(parent);
    bases.AddRange(type.GetInterfaces().Except(type.BaseType?.GetInterfaces() ?? [])
        .Where(contract => contract.Assembly == assembly));
    if (bases.Count > 0)
        output.Append("바탕 형식과 구현 약속 ").Append(string.Join(", ", bases.Select(item => $"`{Name(item)}`")))
        .Append("\n\n");

    var lines = new List<string>();
    lines.AddRange(type.GetConstructors(Declared).Where(Visible).Where(member => !member.IsStatic)
        .Select(member => $"{type.Name.Split('`')[0]}({Parameters(member)})"));
    lines.AddRange(type.GetProperties(Declared).Where(member => Accessors(member).Any(Visible))
        .OrderBy(member => member.Name, StringComparer.Ordinal).Select(member =>
            $"{Access(Accessors(member).All(accessor => !accessor.IsPublic))}{(Accessors(member).First().IsStatic ? "static " : "")}" +
            $"{Name(member.PropertyType)} {member.Name}" +
            $"{(member.GetIndexParameters().Length > 0 ? $"[{string.Join(", ", member.GetIndexParameters().Select(Parameter))}]" : "")}" +
            $" {{ {(member.GetMethod is { } get && Visible(get) ? "get; " : "")}{(member.SetMethod is { } set && Visible(set) ? "set; " : "")}}}"));
    lines.AddRange(type.GetFields(Declared).Where(member => member.IsPublic || member.IsFamily)
        .OrderBy(member => member.Name, StringComparer.Ordinal)
        .Select(member => member.IsLiteral
            ? $"const {Name(member.FieldType)} {member.Name} = {member.GetRawConstantValue()}"
            : $"{Access(member.IsFamily)}{(member.IsStatic ? "static " : "")}{(member.IsInitOnly ? "readonly " : "")}" +
              $"{Name(member.FieldType)} {member.Name}"));
    lines.AddRange(type.GetEvents(Declared).Where(member => member.AddMethod is { } add && Visible(add))
        .OrderBy(member => member.Name, StringComparer.Ordinal)
        .Select(member =>
            $"{(member.AddMethod!.IsStatic ? "static " : "")}event {Name(member.EventHandlerType!)} {member.Name}"));
    lines.AddRange(type.GetMethods(Declared).Where(Visible)
        .Where(member => !member.IsSpecialName || member.Name.StartsWith("op_"))
        .OrderBy(member => member.Name, StringComparer.OrdinalIgnoreCase)
        .Select(member => $"{Access(!member.IsPublic)}{(member.IsStatic ? "static " : "")}{Name(member.ReturnType)}" +
                          $"{(nullability.Create(member.ReturnParameter).ReadState == NullabilityState.Nullable && Nullable.GetUnderlyingType(member.ReturnType) is null ? "?" : "")} {member.Name}" +
                          $"{(member.IsGenericMethodDefinition ? $"<{string.Join(", ", member.GetGenericArguments().Select(Name))}>" : "")}" +
                          $"({Parameters(member)})"));
    output.Append(lines.Count > 0 ? $"```csharp\n{string.Join("\n", lines)}\n```\n\n" : "공개 구성원 없음\n\n");
}

Console.OutputEncoding = Encoding.UTF8;
Console.Out.Write(output.ToString());

static string Access(bool inherited) => inherited ? "protected " : "";

static bool Visible(MethodBase member) => member.IsPublic || member.IsFamily || member.IsFamilyOrAssembly;

static IEnumerable<MethodInfo> Accessors(PropertyInfo member) =>
    new[] { member.GetMethod, member.SetMethod }.OfType<MethodInfo>();

static string Heading(Type type) => (type.DeclaringType is { } outer ? Heading(outer) + "." : "") + Name(type);

static string Parameters(MethodBase member) => string.Join(", ", member.GetParameters().Select(Parameter));

static string Parameter(ParameterInfo parameter)
{
    string prefix = parameter.IsOut ? "out " : parameter.ParameterType.IsByRef ? (parameter.IsIn ? "in " : "ref ") : "";
    string fallback = !parameter.HasDefaultValue ? ""
        : parameter.DefaultValue is null ? " = null/default"
        : parameter.DefaultValue is bool flag ? (flag ? " = true" : " = false")
        : parameter.DefaultValue is string text ? $" = \"{text}\""
        : $" = {parameter.DefaultValue}";
    Type type = parameter.ParameterType.IsByRef ? parameter.ParameterType.GetElementType()! : parameter.ParameterType;

    return $"{prefix}{Name(type)} {parameter.Name}{fallback}";
}

static string Name(Type type)
{
    if (type.IsArray)
        return Name(type.GetElementType()!) + "[]";
    if (type.IsFunctionPointer)
        return "delegate*";
    if (type.IsPointer)
        return Name(type.GetElementType()!) + "*";
    if (type.IsByRef)
        return Name(type.GetElementType()!);
    if (!type.IsGenericType)
        return type.Name;

    return $"{type.Name.Split('`')[0]}<{string.Join(", ", type.GetGenericArguments().Select(Name))}>";
}
