// @category Galaxy2Lab
// Defines one function in a SEPARATE verification project; no whole-game analysis.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;

public class DefineVerificationFunction extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 2) throw new IllegalArgumentException("address name");
        Address address = toAddr(args[0]);
        if (!currentProgram.getMemory().contains(address)) throw new IllegalArgumentException("Unmapped address");
        disassemble(address);
        if (getFunctionAt(address) == null && createFunction(address, args[1]) == null)
            throw new IllegalStateException("Could not define verification function");
        println("GALAXY2_FUNCTION_DEFINED " + address);
    }
}
