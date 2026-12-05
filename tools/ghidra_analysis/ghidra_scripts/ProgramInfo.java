// ProgramInfo.java - print identity of the current program (name, path, SHA-256, base).
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;

public class ProgramInfo extends GhidraScript {
    @Override
    protected void run() throws Exception {
        println("PROGRAM=" + currentProgram.getName());
        println("EXECPATH=" + currentProgram.getExecutablePath());
        println("EXECFORMAT=" + currentProgram.getExecutableFormat());
        try {
            println("SHA256=" + currentProgram.getExecutableSHA256());
        } catch (Exception e) {
            println("SHA256=<error " + e.getMessage() + ">");
        }
        println("IMAGEBASE=" + currentProgram.getImageBase());
        println("LANG=" + currentProgram.getLanguageID());
    }
}
