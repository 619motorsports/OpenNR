// Export local evidence for source recovery.
//@category OpenNR2003

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.LinkedHashSet;
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class ExportRecovery extends GhidraScript {
    private String cell(Object value) {
        return String.valueOf(value).replace("\t", " ").replace("\r", " ").replace("\n", " ");
    }

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) throw new IllegalArgumentException("Supply a local output directory.");
        Path output = Paths.get(args[0]).toAbsolutePath().resolve(currentProgram.getName());
        Files.createDirectories(output.resolve("functions"));
        try (BufferedWriter writer = Files.newBufferedWriter(output.resolve("functions.tsv"), StandardCharsets.UTF_8)) {
            writer.write("address\tname\tsize\tprototype\n");
            for (Function function : currentProgram.getFunctionManager().getFunctions(true)) {
                monitor.checkCancelled();
                writer.write(function.getEntryPoint() + "\t" + cell(function.getName()) + "\t" + function.getBody().getNumAddresses() + "\t" + cell(function.getPrototypeString(false, false)) + "\n");
            }
        }
        try (BufferedWriter writer = Files.newBufferedWriter(output.resolve("calls.tsv"), StandardCharsets.UTF_8)) {
            writer.write("caller\tcallee\tname\n");
            for (Function function : currentProgram.getFunctionManager().getFunctions(true)) {
                monitor.checkCancelled();
                for (Function callee : function.getCalledFunctions(monitor)) {
                    writer.write(function.getEntryPoint() + "\t" + callee.getEntryPoint() + "\t" + cell(callee.getName()) + "\n");
                }
            }
        }
        try (BufferedWriter writer = Files.newBufferedWriter(output.resolve("strings.tsv"), StandardCharsets.UTF_8)) {
            writer.write("address\tvalue\treference\tfunction\n");
            for (Data data : currentProgram.getListing().getDefinedData(true)) {
                monitor.checkCancelled();
                if (!data.hasStringValue()) continue;
                String value = cell(data.getValue());
                ReferenceIterator references = currentProgram.getReferenceManager().getReferencesTo(data.getAddress());
                boolean found = false;
                while (references.hasNext()) {
                    Reference reference = references.next();
                    Function function = getFunctionContaining(reference.getFromAddress());
                    writer.write(data.getAddress() + "\t" + value + "\t" + reference.getFromAddress() + "\t" + (function == null ? "" : function.getEntryPoint()) + "\n");
                    found = true;
                }
                if (!found) writer.write(data.getAddress() + "\t" + value + "\t\t\n");
            }
        }
        DecompInterface decompiler = new DecompInterface();
        LinkedHashSet<Function> functions = new LinkedHashSet<>();
        for (int i = 1; i < args.length; i++) {
            Function function = getFunctionAt(toAddr(args[i]));
            if (function == null) throw new IllegalArgumentException("No function at " + args[i]);
            functions.add(function);
        }
        for (Function function : currentProgram.getFunctionManager().getFunctions(true)) functions.add(function);
        try {
            if (!decompiler.openProgram(currentProgram)) throw new IOException(decompiler.getLastMessage());
            try (BufferedWriter status = Files.newBufferedWriter(output.resolve("decompile.tsv"), StandardCharsets.UTF_8)) {
                status.write("address\tcomplete\terror\n");
                for (Function function : functions) {
                    monitor.checkCancelled();
                    if (function.isExternal() || function.isThunk()) continue;
                    DecompileResults result = decompiler.decompileFunction(function, 30, monitor);
                    boolean complete = result.decompileCompleted() && result.getDecompiledFunction() != null;
                    if (complete) Files.writeString(output.resolve("functions").resolve(function.getEntryPoint() + ".c"), result.getDecompiledFunction().getC(), StandardCharsets.UTF_8);
                    status.write(function.getEntryPoint() + "\t" + complete + "\t" + cell(result.getErrorMessage()) + "\n");
                    status.flush();
                }
            }
        } finally {
            decompiler.dispose();
        }
        println("Export complete: " + output);
    }
}
