// @category Galaxy2Lab
// Read only extraction from a saved analysis. Never runs analysis or mutates the program.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import com.google.gson.GsonBuilder;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.*;

public class ExportFunctionAt extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 2) throw new IllegalArgumentException("address output.json");
        Address address = toAddr(args[0]);
        Function f = getFunctionAt(address);
        if (f == null) { disassemble(address); f = createFunction(address, null); if (f == null) f = getFunctionContaining(address); } if (f == null) throw new IllegalArgumentException("No function at " + address);
        Map<String,Object> result = new LinkedHashMap<>();
        result.put("program", currentProgram.getName());
        result.put("executable_sha256", currentProgram.getExecutableSHA256());
        result.put("entry", f.getEntryPoint().toString());
        result.put("name", f.getName());
        result.put("signature", f.getSignature().toString());
        result.put("return_type", f.getReturnType().getPathName());
        List<String> types = new ArrayList<>();
        for (Variable v : f.getAllVariables())
            types.add(v.getName() + ": " + v.getDataType().getPathName() + ": " + v.getDataType());
        result.put("types", types);
        List<String> insns = new ArrayList<>(), outgoing = new ArrayList<>(), incoming = new ArrayList<>();
        List<Map<String,Object>> encoded = new ArrayList<>();
        InstructionIterator it = currentProgram.getListing().getInstructions(f.getBody(), true);
        while (it.hasNext()) {
            Instruction insn = it.next();
            insns.add(insn.getAddress() + ": " + insn.toString());
            Map<String,Object> bytes = new LinkedHashMap<>();
            bytes.put("address", insn.getAddress().toString());
            bytes.put("hex", java.util.HexFormat.of().formatHex(insn.getBytes()));
            encoded.add(bytes);
            for (Reference ref : insn.getReferencesFrom())
                outgoing.add(ref.getFromAddress() + " -> " + ref.getToAddress() + " " + ref.getReferenceType());
        }
        ReferenceIterator refs = currentProgram.getReferenceManager().getReferencesTo(f.getEntryPoint());
        while (refs.hasNext()) {
            Reference ref = refs.next();
            incoming.add(ref.getFromAddress() + " -> " + ref.getToAddress() + " " + ref.getReferenceType());
        }
        result.put("instructions", insns);
        result.put("instruction_bytes", encoded);
        result.put("outgoing_calls_and_references", outgoing);
        result.put("incoming_references", incoming);
        DecompInterface decomp = new DecompInterface();
        try {
            if (!decomp.openProgram(currentProgram)) throw new IllegalStateException("Decompile open failed");
            DecompileResults d = decomp.decompileFunction(f, 45, monitor);
            if (!d.decompileCompleted()) throw new IllegalStateException(d.getErrorMessage());
            result.put("pseudo_c", d.getDecompiledFunction().getC());
        } finally { decomp.dispose(); }
        result.put("evidence_limit", "Saved analysis and inferred types, not original source or semantic proof");
        Files.writeString(Path.of(args[1]), new GsonBuilder().setPrettyPrinting().create().toJson(result));
        println("GALAXY2_EXPORT_OK " + f.getEntryPoint());
    }
}
