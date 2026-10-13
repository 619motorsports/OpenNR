import java.io.File;
import java.io.PrintWriter;
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.program.model.listing.Function;

public class ExportGraphics extends GhidraScript {
    @Override
    public void run() throws Exception {
        File output = new File(getScriptArgs()[0]).getCanonicalFile();
        File local = new File("H:/OpenNR2003/.local").getCanonicalFile();
        if (!output.toPath().startsWith(local.toPath())) {
            throw new IllegalArgumentException("Output must be inside .local.");
        }
        DecompInterface decompiler = new DecompInterface();
        decompiler.openProgram(currentProgram);
        try (PrintWriter writer = new PrintWriter(output)) {
            writer.println(currentProgram.getName());
            writer.println("Image base: " + currentProgram.getImageBase());
            var functions = currentProgram.getFunctionManager().getFunctions(true);
            while (functions.hasNext()) {
                Function function = functions.next();
                writer.println(function.getEntryPoint() + " " + function.getName()
                    + " size=" + function.getBody().getNumAddresses());
                if (function.isExternal() || function.getBody().getNumAddresses() > 96) {
                    continue;
                }
                var references = currentProgram.getReferenceManager().getReferencesTo(function.getEntryPoint());
                while (references.hasNext()) {
                    var reference = references.next();
                    writer.println("Reference: " + reference.getFromAddress() + " " + reference.getReferenceType());
                }
                var instructions = currentProgram.getListing().getInstructions(function.getBody(), true);
                while (instructions.hasNext()) {
                    var instruction = instructions.next();
                    writer.println(instruction.getAddress() + " " + instruction);
                }
                var result = decompiler.decompileFunction(function, 15, monitor);
                if (result.decompileCompleted()) {
                    writer.println(result.getDecompiledFunction().getC());
                }
            }
        } finally {
            decompiler.dispose();
        }
    }
}
