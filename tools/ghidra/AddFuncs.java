// AddFuncs.java -- Ghidra script for LobotomizedQuake.
// Reads LobotomizedQuake\build\candidates.txt ("addr kinds ..." lines from tools/findfuncs.py),
// disassembles and creates a function at each address, then re-exports
// LobotomizedQuake\quake0_codemap.txt. Weak candidates (no CALL/BSR/PTR/MANUAL evidence) that
// already fall inside an existing function are skipped.
// Run it with QUAKE_0.BIN open; it asks where the LobotomizedQuake folder is.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.data.Undefined;
import java.io.*;
public class AddFuncs extends GhidraScript {
  public void run() throws Exception {
    String DIR = askDirectory("Where is the LobotomizedQuake folder?", "Choose").getPath() + File.separator;
    int made=0, existed=0, failed=0, inside=0; StringBuilder fails=new StringBuilder(), ins=new StringBuilder();
    BufferedReader br = new BufferedReader(new FileReader(DIR + "build\\candidates.txt"));
    String line;
    while ((line = br.readLine()) != null) {
      line = line.trim(); if (line.isEmpty()) continue;
      String[] p = line.split("\\s+");
      long v = Long.parseLong(p[0], 16);
      boolean weak = p.length > 1 && !p[1].contains("CALL") && !p[1].contains("BSR") && !p[1].contains("PTR") && !p[1].contains("MANUAL");
      Address a = toAddr(v);
      if (getFunctionAt(a) != null) { existed++; continue; }
      if (weak && getFunctionContaining(a) != null) { inside++; ins.append(String.format(" %08x", v)); continue; }
      if (getInstructionAt(a) == null) {
        Data d = getDataContaining(a);
        if (d != null && (d.getDataType() instanceof Undefined || d.getDataType().getName().startsWith("undefined")))
          clearListing(d.getMinAddress(), d.getMaxAddress());
        disassemble(a);
      }
      Function f = (getInstructionAt(a) != null) ? createFunction(a, null) : null;
      if (f != null) made++; else { failed++; fails.append(String.format(" %08x", v)); }
    }
    br.close();
    println("created " + made + ", already " + existed + ", inside another function " + inside + ins + ", failed " + failed + fails);
    PrintWriter pw = new PrintWriter(new FileWriter(DIR + "quake0_codemap.txt"));
    FunctionIterator fi = currentProgram.getFunctionManager().getFunctions(true);
    int nf=0; while (fi.hasNext()) { Function f = fi.next(); pw.println(String.format("F %08x %d %s", f.getEntryPoint().getOffset(), f.getBody().getNumAddresses(), f.getName())); nf++; }
    InstructionIterator ii = currentProgram.getListing().getInstructions(true);
    int ni=0; while (ii.hasNext()) { Instruction i = ii.next(); pw.println(String.format("I %08x %d", i.getAddress().getOffset(), i.getLength())); ni++; }
    pw.close(); println("exported functions " + nf + " instructions " + ni);
  }
}
