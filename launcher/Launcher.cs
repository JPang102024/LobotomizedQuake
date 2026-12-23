// LobotomizedQuake.exe -- starts the player's own copy of Quake (USA) for the Saturn in Ymir.
//
// It works in the folder it is in:
//   data\          the player's disc image (.cue and .bin files); only ever read
//   *\ymir-sdl3.exe  the player's Ymir folder, with a Saturn BIOS in its roms\ipl folder
//   changes.patch  optional: our changes to the game, made by tools/makepatch.py
//   patched\       made by the launcher when there is a patch: a changed copy of the data track
//
// While the game runs, it stays in the background and turns the mouse wheel into the game's weapon
// buttons, because the Saturn's mouse has no wheel. It closes together with Ymir.
//
// Options, for testing:  --check FILE  write the result to FILE and don't start Ymir
//
// Built by launcher/build.ps1 with the C# 5 compiler that comes with Windows.
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;
using System.Windows.Forms;

[assembly: AssemblyTitle("LobotomizedQuake launcher")]
[assembly: AssemblyProduct("LobotomizedQuake (unofficial)")]
[assembly: AssemblyVersion("1.0.0.0")]

class Problem : Exception
{
    public string Folder;       // opened in Explorer after the message
    public Problem(string text, string folder = null) : base(text) { Folder = folder; }
}

// one 2352-byte CD-ROM mode 1 sector, and the file system on top of it
static class Disc
{
    public const int Sector = 2352, Data = 2048;
    static readonly uint[] edc = new uint[256];
    static readonly byte[] fwd = new byte[256], back = new byte[256];

    static Disc()
    {
        for (int i = 0; i < 256; i++) {
            uint e = (uint)i;
            for (int k = 0; k < 8; k++) e = e >> 1 ^ ((e & 1) != 0 ? 0xD8018001u : 0);
            edc[i] = e;
            int j = i << 1 ^ ((i & 0x80) != 0 ? 0x11D : 0);
            fwd[i] = (byte)j; back[i ^ j] = (byte)i;
        }
    }

    static void Parity(byte[] s, int majors, int minors, int step, int inc, int at)
    {
        int size = majors * minors;
        for (int major = 0; major < majors; major++) {
            int k = (major >> 1) * step + (major & 1), a = 0, b = 0;
            for (int n = 0; n < minors; n++) {
                int x = s[12 + k];
                k += inc; if (k >= size) k -= size;
                a = fwd[a ^ x]; b ^= x;
            }
            a = back[fwd[a] ^ b];
            s[at + major] = (byte)a; s[at + major + majors] = (byte)(a ^ b);
        }
    }

    // fill in the error detection and correction codes after the data changed
    public static void Seal(byte[] s)
    {
        uint e = 0;
        for (int i = 0; i < 2064; i++) e = e >> 8 ^ edc[(e ^ s[i]) & 255];
        BitConverter.GetBytes(e).CopyTo(s, 2064);
        Array.Clear(s, 2068, 8);
        Parity(s, 86, 24, 2, 86, 2076);
        Parity(s, 52, 43, 86, 88, 2248);
    }

    public static byte[] ReadSector(Stream f, long n)
    {
        var s = new byte[Sector]; int got = 0, r;
        f.Position = n * Sector;
        while (got < Sector && (r = f.Read(s, got, Sector - got)) > 0) got += r;
        bool ok = got == Sector && s[0] == 0 && s[11] == 0 && s[15] == 1;
        for (int i = 1; i < 11; i++) ok &= s[i] == 0xff;
        if (!ok) throw new InvalidDataException();
        return s;
    }

    public static byte[] Read(Stream f, int start, int size)
    {
        var o = new byte[size];
        for (int at = 0; at < size; at += Data)
            Buffer.BlockCopy(ReadSector(f, start + at / Data), 16, o, at, Math.Min(Data, size - at));
        return o;
    }

    public class Entry { public int DirSector, DirOffset, Start, Size; }

    // the directory entry of the program, which is called "0"
    public static Entry FindProgram(Stream f)
    {
        byte[] v = Read(f, 16, Data);
        if (Encoding.ASCII.GetString(v, 1, 5) != "CD001") throw new InvalidDataException();
        int start = BitConverter.ToInt32(v, 158), size = BitConverter.ToInt32(v, 166);
        if (start < 16 || size <= 0 || size > 1 << 20) throw new InvalidDataException();
        byte[] d = Read(f, start, size);
        for (int i = 0; i < size; ) {
            int n = d[i];
            if (n == 0) { i = (i / Data + 1) * Data; continue; }
            if (i + n > size || n < 34) throw new InvalidDataException();
            string name = Encoding.ASCII.GetString(d, i + 33, Math.Min((int)d[i + 32], n - 33));
            if (name.Split(';')[0].TrimEnd('.') == "0") {
                var e = new Entry { DirSector = start + i / Data, DirOffset = i % Data, Start = BitConverter.ToInt32(d, i + 2), Size = BitConverter.ToInt32(d, i + 10) };
                if (e.Start < 16 || e.Size <= 0 || e.Size > 1 << 22) throw new InvalidDataException();
                return e;
            }
            i += n;
        }
        throw new InvalidDataException();
    }
}

// Mouse wheel: up = next weapon, down = previous one. Ymir can't use the wheel for a pad button, so
// this sends the keys of those buttons to Ymir's window, only while that window is in front.
class Wheel : NativeWindow
{
    [StructLayout(LayoutKind.Sequential)] struct Device { public ushort Page, Usage; public uint Flags; public IntPtr Target; }
    [DllImport("user32.dll", SetLastError = true)] static extern bool RegisterRawInputDevices(Device[] d, uint n, uint size);
    [DllImport("user32.dll")] static extern uint GetRawInputData(IntPtr h, uint command, byte[] data, ref uint size, uint header);
    [DllImport("user32.dll")] static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out int pid);
    [DllImport("user32.dll")] static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
    [DllImport("user32.dll")] static extern uint MapVirtualKey(uint key, uint type);

    const int Down = 3, Up = 2;             // how long a key is held and let go, in steps of about 16 ms
    readonly Process ymir;
    readonly char next, previous;
    readonly Timer timer = new Timer { Interval = 15 };
    readonly Queue<char> todo = new Queue<char>();
    IntPtr window; char held; int left, turned, ticks;

    public Wheel(Process p, char nextKey, char previousKey)
    {
        ymir = p; next = nextKey; previous = previousKey;
        CreateHandle(new CreateParams());
        // 0x100: also while another program (Ymir) has the focus
        var d = new[] { new Device { Page = 1, Usage = 2, Flags = 0x100, Target = Handle } };
        RegisterRawInputDevices(d, 1, (uint)Marshal.SizeOf(typeof(Device)));
        timer.Tick += (o, e) => Step();
        timer.Start();
    }

    protected override void WndProc(ref Message m)
    {
        if (m.Msg == 0xff) {                // WM_INPUT
            var b = new byte[64]; uint size = 64, header = (uint)(8 + 2 * IntPtr.Size);
            uint got = GetRawInputData(m.LParam, 0x10000003, b, ref size, header);
            int at = (int)header;           // RAWMOUSE: flags, padding, button flags, button data
            if (got != uint.MaxValue && got >= at + 8 && BitConverter.ToInt32(b, 0) == 0 && (BitConverter.ToUInt16(b, at + 4) & 0x400) != 0)
                Turn(BitConverter.ToInt16(b, at + 6));
        }
        base.WndProc(ref m);
    }

    void Turn(int amount)
    {
        int pid; IntPtr h = GetForegroundWindow();
        GetWindowThreadProcessId(h, out pid);
        if (pid != ymir.Id) { turned = 0; return; }
        window = h;
        if (turned != 0 && turned > 0 != amount > 0) turned = 0;
        for (turned += amount; Math.Abs(turned) >= 120; turned -= 120 * Math.Sign(turned))
            if (todo.Count < 4) todo.Enqueue(turned > 0 ? next : previous);
    }

    void Key(char k, bool down)
    {
        uint l = 1 | MapVirtualKey(k, 0) << 16 | (down ? 0 : 0xc0000000);
        PostMessage(window, down ? 0x100u : 0x101u, (IntPtr)k, (IntPtr)unchecked((int)l));
    }

    void Step()
    {
        if (++ticks % 30 == 0 && ymir.HasExited) { timer.Stop(); Application.Exit(); return; }
        if (left > 0) { left--; return; }
        if (held != 0) { Key(held, false); held = (char)0; left = Up; }
        else if (todo.Count > 0) { held = todo.Dequeue(); Key(held, true); left = Down; }
    }

    // the keyboard key of a Control Pad button in Ymir's settings
    public static char KeyOf(string ymirExe, string button, char normal)
    {
        try {
            string t = File.ReadAllText(Path.Combine(Path.GetDirectoryName(ymirExe), "Ymir.toml"));
            int i = t.IndexOf("[Input.Port1.ControlPad.Binds]", StringComparison.Ordinal);
            if (i < 0) return normal;
            Match m = new Regex("^\\s*" + button + " = \\[(.*)\\]", RegexOptions.Multiline).Match(t, i);
            if (!m.Success) return normal;
            Match k = Regex.Match(m.Groups[1].Value, "'([A-Z])'");
            return k.Success ? k.Groups[1].Value[0] : normal;
        }
        catch (IOException) { return normal; }
        catch (UnauthorizedAccessException) { return normal; }
        catch (ArgumentException) { return normal; }
    }
}

static class Launcher
{
    const string Name = "LobotomizedQuake";
    const string OriginalSha1 = "af4a997e94f03811ac060987b9fe1dbbeaeb2ff0";
    const string Emulator = "ymir-sdl3.exe";
    static string home;

    static string Sha1(byte[] b)
    {
        using (var h = SHA1.Create()) return BitConverter.ToString(h.ComputeHash(b)).Replace("-", "").ToLowerInvariant();
    }

    // files called NAME in DIR or up to DEPTH folders below it
    static IEnumerable<string> Find(string dir, string name, int depth)
    {
        string[] files, dirs;
        try { files = Directory.GetFiles(dir, name); dirs = depth > 0 ? Directory.GetDirectories(dir) : new string[0]; }
        catch (UnauthorizedAccessException) { yield break; }
        foreach (string f in files) yield return f;
        foreach (string d in dirs) foreach (string f in Find(d, name, depth - 1)) yield return f;
    }

    static string FindYmir()
    {
        var e = Find(home, Emulator, 3).ToList();
        if (e.Count == 0)
            throw new Problem("Ymir was not found.\n\nYmir is the Saturn emulator that runs the game. Put its whole folder (the one with " + Emulator +
                " in it) inside this folder, then start " + Name + " again.", home);
        // with several versions, take the newest
        return e.OrderByDescending(x => { try { return File.GetLastWriteTimeUtc(x); } catch (IOException) { return DateTime.MinValue; } }).First();
    }

    static void CheckBios(string ymir)
    {
        string near = Path.Combine(Path.GetDirectoryName(ymir), "roms", "ipl");
        string user = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData), "StrikerX3", "Ymir", "roms", "ipl");
        foreach (string d in new[] { near, user })
            if (Directory.Exists(d) && Find(d, "*", 2).Any(f => new FileInfo(f).Length == 512 * 1024)) return;
        Directory.CreateDirectory(near);
        throw new Problem("Ymir needs a Saturn BIOS file.\n\nPut the BIOS from your own console (a 512 KB file) in this folder, then start " + Name + " again:\n\n" + near, near);
    }

    class Image { public string Cue, Text; public List<string> Files; public byte[] Program; public Disc.Entry Entry; }

    static readonly Regex FileLine = new Regex("^(\\s*FILE\\s+)(?:\"([^\"]+)\"|(\\S+))(\\s+\\S+\\s*)$", RegexOptions.Multiline | RegexOptions.IgnoreCase);

    static string FileOf(Match m) { return m.Groups[2].Success ? m.Groups[2].Value : m.Groups[3].Value; }

    static Image FindDisc()
    {
        string data = Path.Combine(home, "data");
        Directory.CreateDirectory(data);
        var cues = Find(data, "*.cue", 2).ToList();
        if (cues.Count == 0)
            throw new Problem("The game was not found.\n\nPut your own disc image of Quake (USA) for the Sega Saturn in the data folder: the .cue file and all of its .bin files. Then start " + Name + " again.", data);
        string why = null;
        foreach (string cue in cues) {
            var im = new Image { Cue = cue, Text = File.ReadAllText(cue).Replace("\r\n", "\n"), Files = new List<string>() };
            string missing = null, dir = Path.GetDirectoryName(cue), label = Path.GetFileName(cue);
            try {
                foreach (Match m in FileLine.Matches(im.Text)) {
                    string f = Path.GetFullPath(Path.Combine(dir, FileOf(m)));
                    im.Files.Add(f);
                    if (missing == null && !File.Exists(f)) missing = FileOf(m);
                }
            } catch (ArgumentException) { im.Files.Clear(); }
            if (im.Files.Count == 0) { why = label + " is not a usable .cue file."; continue; }
            if (missing != null) { why = "Part of the disc image is missing:\n\n" + missing + "\n\nPut it next to " + label + "."; continue; }
            try {
                using (var f = File.OpenRead(im.Files[0])) { im.Entry = Disc.FindProgram(f); im.Program = Disc.Read(f, im.Entry.Start, im.Entry.Size); }
            } catch (InvalidDataException) { why = label + " is not a disc image that " + Name + " can read. It needs a Quake (USA) image made of .cue and .bin files."; continue; }
            if (Sha1(im.Program) != OriginalSha1) { why = label + " is a different game or a different version.\n\nThis needs Quake (USA) for the Sega Saturn, unmodified (product number MK-081066)."; continue; }
            return im;
        }
        throw new Problem(why, data);
    }

    // apply the patch file to the program; null when there is none
    static byte[] ApplyPatch(byte[] program, string path)
    {
        if (!File.Exists(path)) return null;
        var bad = new Problem("The file " + Path.GetFileName(path) + " is damaged. Download " + Name + " again.");
        try {
            string[] t = File.ReadAllLines(path).Where(x => x.Trim() != "" && x[0] != '#').ToArray();
            if (t[0].Trim() != "LobotomizedQuake patch 1") throw new Problem("This patch needs a newer version of " + Name + ".");
            string from = t[1].Split(' ')[1].Trim(), to = t[2].Split(' ')[1].Trim();
            int size = int.Parse(t[3].Split(' ')[1], CultureInfo.InvariantCulture);
            if (from != OriginalSha1 || size <= 0 || size > (program.Length + Disc.Data - 1) / Disc.Data * Disc.Data) throw bad;
            var o = new byte[size];
            Buffer.BlockCopy(program, 0, o, 0, Math.Min(size, program.Length));
            foreach (string l in t.Skip(4)) {
                string[] p = l.Split(' ');
                int at = int.Parse(p[0], NumberStyles.HexNumber, CultureInfo.InvariantCulture);
                for (int i = 0; i < p[1].Length / 2; i++) o[at + i] = byte.Parse(p[1].Substring(2 * i, 2), NumberStyles.HexNumber, CultureInfo.InvariantCulture);
            }
            if (Sha1(o) != to) throw bad;
            return o;
        }
        catch (IndexOutOfRangeException) { throw bad; }
        catch (FormatException) { throw bad; }
        catch (OverflowException) { throw bad; }
    }

    static string Relative(string from, string to)
    {
        string r = Uri.UnescapeDataString(new Uri(from + "\\").MakeRelativeUri(new Uri(to)).ToString());
        return r.Replace('/', '\\');
    }

    // a changed copy of the data track, and a .cue that uses the player's own files for the rest
    static string MakePatchedDisc(Image im, byte[] prog)
    {
        string dir = Path.Combine(home, "patched"), cue = Path.Combine(dir, "Quake (patched).cue"), bin = Path.Combine(dir, "Quake (patched).bin"), stamp = Path.Combine(dir, "stamp.txt");
        var src = new FileInfo(im.Files[0]);
        string want = Sha1(prog) + "\r\n" + im.Cue + "\r\n" + src.FullName + "\r\n" + src.Length + "\r\n" + src.LastWriteTimeUtc.Ticks + "\r\n";
        if (File.Exists(stamp) && File.Exists(cue) && File.Exists(bin) && new FileInfo(bin).Length == src.Length && File.ReadAllText(stamp) == want) return cue;

        Directory.CreateDirectory(dir);
        File.Delete(stamp);                 // written last, so an interrupted copy is made again
        File.Copy(src.FullName, bin, true);
        File.SetAttributes(bin, FileAttributes.Normal);
        using (var f = new FileStream(bin, FileMode.Open, FileAccess.ReadWrite)) {
            int room = (im.Entry.Size + Disc.Data - 1) / Disc.Data;
            for (int k = 0; k < room; k++) {
                byte[] s = Disc.ReadSector(f, im.Entry.Start + k);
                Array.Clear(s, 16, Disc.Data);
                int n = Math.Min(Disc.Data, prog.Length - k * Disc.Data);
                if (n > 0) Buffer.BlockCopy(prog, k * Disc.Data, s, 16, n);
                Disc.Seal(s);
                f.Position = (long)(im.Entry.Start + k) * Disc.Sector; f.Write(s, 0, s.Length);
            }
            if (prog.Length != im.Entry.Size) {     // the directory holds the size in both byte orders
                byte[] s = Disc.ReadSector(f, im.Entry.DirSector), b = BitConverter.GetBytes(prog.Length);
                int at = 16 + im.Entry.DirOffset + 10;
                b.CopyTo(s, at); Array.Reverse(b); b.CopyTo(s, at + 4);
                Disc.Seal(s);
                f.Position = (long)im.Entry.DirSector * Disc.Sector; f.Write(s, 0, s.Length);
            }
            var e = Disc.FindProgram(f);
            if (Sha1(Disc.Read(f, e.Start, e.Size)) != Sha1(prog)) throw new IOException("the patched disc could not be checked");
        }
        int i = 0;
        string text = FileLine.Replace(im.Text, m => {
            string p = im.Files[i++];
            return m.Groups[1].Value + "\"" + (p == im.Files[0] ? Path.GetFileName(bin) : Relative(dir, p)) + "\"" + m.Groups[4].Value;
        });
        File.WriteAllText(cue, text.Replace("\n", "\r\n"), new UTF8Encoding(false));
        File.WriteAllText(stamp, want);
        return cue;
    }

    [STAThread]
    static int Main(string[] args)
    {
        home = Path.GetDirectoryName(Path.GetFullPath(Assembly.GetExecutingAssembly().Location));
        string log = args.Length == 2 && args[0] == "--check" ? args[1] : null;
        string error, folder = null;
        try {
            string ymir = FindYmir();
            Image im = FindDisc();
            CheckBios(ymir);
            byte[] prog = ApplyPatch(im.Program, Path.Combine(home, "changes.patch"));
            string cue = prog == null || Sha1(prog) == OriginalSha1 ? im.Cue : MakePatchedDisc(im, prog);
            if (log != null) { File.WriteAllText(log, "OK\r\n" + ymir + "\r\n" + cue + "\r\n"); return 0; }
            Process game = Process.Start(new ProcessStartInfo(ymir, "\"" + cue + "\"") { WorkingDirectory = Path.GetDirectoryName(ymir), UseShellExecute = false });
            var wheel = new Wheel(game, Wheel.KeyOf(ymir, "Z", 'O'), Wheel.KeyOf(ymir, "Y", 'I'));
            Application.Run();
            GC.KeepAlive(wheel);
            return 0;
        }
        catch (Problem e) { error = e.Message; folder = e.Folder; }
        catch (IOException e) { error = "A file could not be read or written. If the game is already running, close Ymir and try again.\n\n" + e.Message; }
        catch (UnauthorizedAccessException e) { error = "Windows did not allow a file to be read or written.\n\n" + e.Message; }
        catch (System.ComponentModel.Win32Exception e) { error = "Ymir could not be started.\n\n" + e.Message; }
        if (log != null) { File.WriteAllText(log, "PROBLEM\r\n" + error + "\r\n"); return 1; }
        MessageBox.Show(error, Name, MessageBoxButtons.OK, MessageBoxIcon.Information);
        if (folder != null && Directory.Exists(folder)) Process.Start("explorer.exe", "\"" + folder + "\"");
        return 1;
    }
}
