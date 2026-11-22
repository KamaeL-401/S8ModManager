import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.decompiler.DecompInterface;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.symbol.SourceType;
import java.nio.file.Files;
import java.nio.file.Path;

// 지정한 범위만 역어셈블·함수로 만들어 디컴파일한다. 전체 자동 분석은 하지 않는다.
public class DecompRanges extends GhidraScript {
    public void run() throws Exception {
        String list = getScriptArgs()[0];
        String out = getScriptArgs()[1];
        DecompInterface decompiler = new DecompInterface();
        decompiler.openProgram(currentProgram);
        for (String line : Files.readAllLines(Path.of(list))) {
            if (line.isBlank())
                continue;
            String[] fields = line.split("\\t");
            var start = toAddr(Long.parseUnsignedLong(fields[0], 16));
            var end = toAddr(Long.parseUnsignedLong(fields[1], 16) - 1);
            var body = new AddressSet(start, end);
            try {
                new DisassembleCommand(start, body, true).applyTo(currentProgram, monitor);
                var function = getFunctionAt(start);
                if (function == null)
                    function = currentProgram.getFunctionManager().createFunction("f_" + fields[2], start, body,
                            SourceType.USER_DEFINED);
                var result = decompiler.decompileFunction(function, 600, monitor);
                Files.writeString(Path.of(out, fields[2] + ".c"),
                        result.decompileCompleted() ? result.getDecompiledFunction().getC() : result.getErrorMessage());
                println("DONE " + fields[2]);
            } catch (Exception e) {
                println("FAIL " + fields[2] + " " + e);
            }
        }
        decompiler.dispose();
    }
}
