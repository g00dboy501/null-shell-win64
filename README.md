# Null (v1.1.3)

A lightweight, fast and windows-native shell.

## Details

Null is a single, stand-alone, PE for windows x86_64 (64 bits). Works in older versions (tested in **Windows 7**). It is meant not to substitute important shells (such as `cmd`), but to be the perfect second chance. It is Lightweight (precisely 47'104 bytes in the precompiled executable), really fast booting up and running. Yet, it is not perfect. <br><br>
Its syntax may result weird at first, but it's meant around the user. Easy file management, templates (yep, templates!) and much more. **But, it is NOT finished yet and may have bugs.**

## Windows defender

It is 100% safe if used correctly, but windows defender will probably flag it because it uses APIs and advanced filesystem. If you don't trust the pre-compiled PE, compile the file yourself. It is a single C source file, no dependancies, and if you still don't trust it... Read all the 594 lines.<br><br>

# Warning

If used wrong, **IT CAN PERMANENTLY DELETE FILES OR WHOLE DIRECTORIES, USE CAREFULLY!** It is a shell, capable of moving, renaming, creating and deleting files and directories. Its variable system is **VULNERABLE TO COMMAND INJECTION**, because the variables get expanded into their values **BEFORE** the command is executed. Due to the vulnerability, it doesn't have multiple commands by design. 

---
For more information, [read the guide](GUIDE.md).
