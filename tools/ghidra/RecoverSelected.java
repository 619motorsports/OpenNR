// Recover missing function boundaries and export local evidence.
//@category OpenNR2003

import java.nio.file.*;
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

public class RecoverSelected extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) throw new IllegalArgumentException("Supply a local output directory and function addresses.");
        Path output = Paths.get(args[0]).toAbsolutePath().normalize();
        Path local = Paths.get("H:/OpenNR2003/.local").toAbsolutePath().normalize();
        if (!output.startsWith(local)) throw new IllegalArgumentException("Output must stay in .local.");
        Files.createDirectories(output);
        DecompInterface decompiler = new DecompInterface();
        try {
            if (!decompiler.openProgram(currentProgram)) throw new IllegalStateException(decompiler.getLastMessage());
            for (int i = 1; i < args.length; i++) {
                monitor.checkCancelled();
                Address address = toAddr(args[i]);
                Function function = getFunctionAt(address);
                if (function == null) {
                    Function containing = getFunctionContaining(address);
                    if (containing != null) throw new IllegalStateException(address + " belongs to " + containing.getEntryPoint());
                    if (getInstructionAt(address) == null && !disassemble(address)) throw new IllegalStateException("Cannot disassemble " + address);
                    function = createFunction(address, null);
                    if (function == null) throw new IllegalStateException("Cannot create function at " + address);
                    decompiler.flushCache();
                }
                StringBuilder evidence = new StringBuilder(currentProgram.getName() + " " + address + "\n");
                var references = currentProgram.getReferenceManager().getReferencesTo(address);
                while (references.hasNext()) evidence.append("Reference: ").append(references.next()).append('\n');
                var instructions = currentProgram.getListing().getInstructions(function.getBody(), true);
                while (instructions.hasNext()) {
                    var instruction = instructions.next();
                    evidence.append(instruction.getAddress()).append(' ').append(instruction).append('\n');
                }
                Files.writeString(output.resolve(address + ".asm"), evidence);
                var result = decompiler.decompileFunction(function, 30, monitor);
                if (!result.decompileCompleted() || result.getDecompiledFunction() == null) throw new IllegalStateException(result.getErrorMessage());
                Files.writeString(output.resolve(address + ".c"), result.getDecompiledFunction().getC());
                println("Recovered " + address + " with " + function.getBody().getNumAddresses() + " bytes");
            }
        } finally {
            decompiler.dispose();
        }
    }
}
