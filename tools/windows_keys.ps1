# press keys for main.exe of this folder as a learner does at the keyboard, and write what it prints to keys.txt
# usage: powershell -File tools\windows_keys.ps1 -Keys one,Enter,Ctrl+Z,Enter
#
# Windows hands each key of a keyboard to a program as two events in the input of its console: down and up. This script
# writes the same events, so Ctrl+Z goes the whole way through Windows. Only the keyboard and the window are missing.
# It needs a console of its own, tools\windows_commands.ps1 starts it with Start-Process.
param([string] $Keys)
$ErrorActionPreference = 'Stop'

# the call of Windows that writes the events
$keyboard = @'
using System;
using System.ComponentModel;
using System.Runtime.InteropServices;

public static class Keyboard
{
    // INPUT_RECORD of Windows with a KEY_EVENT_RECORD inside
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    public struct KeyEvent
    {
        public short EventType;
        public int IsDown;
        public short RepeatCount;
        public short VirtualKey;
        public short ScanCode;
        public char Character;
        public int ControlKeys;
    }

    [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    static extern IntPtr CreateFileW(string name, uint access, uint share, IntPtr security, uint disposition, uint flags,
                                     IntPtr template);

    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool WriteConsoleInputW(IntPtr input, KeyEvent[] events, uint count, out uint written);

    public static void Press(char character, bool withControl)
    {
        // open the input of this console to read and write, whatever the standard input is
        IntPtr input = CreateFileW("CONIN$", 0xC0000000, 3, IntPtr.Zero, 3, 0, IntPtr.Zero);

        // the number of a key is its capital letter, Ctrl+A gives the character 1
        KeyEvent press = new KeyEvent();
        press.EventType = 1;
        press.IsDown = 1;
        press.RepeatCount = 1;
        press.VirtualKey = (short)(withControl ? character + 64 : char.ToUpperInvariant(character));
        press.Character = character;
        press.ControlKeys = withControl ? 8 : 0;
        KeyEvent release = press;
        release.IsDown = 0;

        uint written;
        if (!WriteConsoleInputW(input, new KeyEvent[] { press, release }, 2, out written)) {
            throw new Win32Exception();
        }
    }
}
'@

# an error goes to the file too, because nobody sees the console
try {
    Add-Type -TypeDefinition $keyboard
    foreach ($key in $Keys.Split(',')) {
        if ($key -eq 'Enter') {
            [Keyboard]::Press([char] 13, $false)
        } elseif ($key.StartsWith('Ctrl+')) {
            [Keyboard]::Press([char] ([int] $key[5] - 64), $true)
        } else {
            $key.ToCharArray() | ForEach-Object { [Keyboard]::Press($_, $false) }
        }
    }
    cmd /c 'main.exe > keys.txt'
} catch {
    "windows_keys.ps1: $_" | Set-Content keys.txt -Encoding ascii
}
