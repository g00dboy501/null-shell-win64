# Null (v1.1.3) - Builtin commands

## Setup
To set Null up, you need a directory, a variable and nothing more. For Null to work perfectly, you need:
* A global environment variable called `NULLHOME` containing the path to the Null PE
* A directory called `templates` in the same directory (ex.: `NULLHOME = C:\Users\YourName\Null; %NULLHOME%\templates`)

Nothing more. Just those two and the executable. If you are compiling it yourself, here are the flags I used:
```
gcc null.c -Os -s -DNDEBUG -flto -o null
```

# Builtins

Null has a LOT of builtin commands, for multiple purposes.

## Generals

### nop
**Syntax:** `nop` <br>
Does nothing, always returns 0
### cls
**Syntax:** `cls`<br>
Clears the screen using WinAPIs
### pr
**Syntax:** `pr <args>`<br>
Prints something to the screen. **Ignores escapes.**<br>
**Example:** 
```
pr Hello, World!
```
### shp
**Syntax:** `shp`<br>
Shows current working position.
### cd
**Syntax:** `cd <path>`<br>
Modifies working position. If \<path\> is empty, returns to `NULLHOME`
**Example:**
```
cd C:\Users\YourName
```
(Note: echoes the path right after use)
### ext
**Syntax:** `ext`<br>
Prints last exit code
### exit
**Syntax:** `exit`<br>
Closes the current instance of null (way different from `ext`)
### if
**Syntax:** `if <condition>`<br>
Evaluates a simple condition (just two values and operator, no logic &&, || and !) and executes (if true) until `endif`. **Notes:** doesn't have else/else if, can't be nested.
### endif
Stops conditioned block.
### read
**Syntax:** `read <variable>`<br>
Reads input from stdin in the variable called \<variable\>.
## Externs
### run
**Syntax:** `run <process>`<br>
Runs a process in the same console without waiting for it to end (Fire & Forget).
**Example:**
```
run notepad.exe
```
### runw
**Syntax:** `runw <process>`<br>
Runs a process in the same console while waiting for it to end (standard use).
**Example:**
```
runw gcc -v
```
### runn
**Syntax:** `runn <process>`<br>
Runs a process in a new console without waiting for it to end.
**Example:**
```
runn cmd
```
### runwn
**Syntax:** `runwn <process>`<br>
Runs a process in a new console and waits for it to end.
**Example:**
```
runwn gdb your_program.exe
```
### implicit 
**Syntax:** `<process> <args>`<br>
Uses `runw`, just implicitly
### runs
**Syntax:** `runs <script>`<br>
Runs a file as a null script. The extension has to be explicit, and can be any (accepts literally any extension). The standard is `.nsh`, but it could interfere with NSIS, so use what you want.
## File control
### frwca (or filew)
**Syntax:** `frwca/filew <file>`<br>
Opens \<file\> in the global handle. `filew` is just an alias. Creates always from 0.
**Example:**
```
frwca example.txt
```
### frwcn
**Syntax:** `frwcn <file>`<br>
Opens \<file\> in the global handle. Creates from 0, fails if file already exists.
**Example:**
```
frwcn example.txt
```
### frwon
**Syntax:** `frwon <file>`<br>
Opens \<file\> in the global handle. Opens a file ONLY if it exists without resetting it.
**Example:**
```
frwon example.txt
```
### frwoa (or filea)
**Syntax:** `frwoa/filea <file>`<br>
Opens \<file\> in the global handle. Opens a file like `frwon`, doesn't fail if file doesn't exists by creating it. `filea` is an alias.
**Example:**
```
frwoa example.txt
```
### mkdir
**Syntax:** `mkdir <name>`<br>
Creates a directory called \<name\>.
### rmvdir
**Syntax:** `rmvdir <name>`<br>
Deletes a directory called \<name\>.
### rmvf
**Syntax:** `rmvf <file>`<br>
Delets the file called \<file\>.
### rmvf
**Syntax:** `rmvf <file>`<br>
Delets the file called \<file\>.
### movef
**Syntax:** `movef <file1>, <file2>`<br>
Moves the content in \<file1\> into \<file2\>. Works for renaming too.
### closef
**Syntax:** `closef`<br>
Closes the global file handle. Essential to save modifies.
### prf
**Syntax:** `prf <args>`<br>
Prints something into the file indicated in the global handle; just like `pr` does in the screen.
### cat
**Syntax:** `cat <file>`<br>
Picks the content in the file \<file\> and prints it, line by line. Doesn't require the file to be on the global handle.
### setenv
**Syntax:** `setenv <name> <value>`<br>
Creates a local variable called \<name\> and assigns \<value\> to it. If \<value\> is empty, assigns "undefined". The variable is 100% local and won't overwrite important things like `%PATH%`, don't worry.
### copyof
**Syntax:** `copyof <file\> <file2`<br>
Copies the content in \<file1\> into \<file2\>. Overwrites if existing.
### copyf
**Syntax:** `copyf <file\> <file2`<br>
Copies the content in \<file1\> into \<file2\>. Fails if existing.
### dir
**Syntax:** `dir <extension>`<br>
Elencates every file with extension \<extension\> in the current directory, with time and date and size in bytes. At the end, gives sum of size in bytes and kilobytes and a count of the files and the directories. if \<extension\> is empty, elencates everything. 
### template
**Syntax:** `template <template_name> <dirname>`<br>
Creates a directory called \<dirname\> following the lines in the \<template_name\> template. If the template doesn't exist, creates empty directory.
# Examples & templates
Some of those are complicated, so here are some examples of how these work together.
### Writing into a file
```
frwca example.txt
prf Whatever you want.
closef
```
### Using variables
To use a variable, you just type the dollar sign ($) followed by the name (ex.: `$var`). to get a literal $, double it. if the name of the variable is not valid, it will be ignored. Names can contain alphanumeric characters and underscores.
## Templates
Since there is not a builtin command to generate a template, yet, here is how to generate one by hand:<br>
It follows a simple syntax: `name.ext=value` (doesn't support escapes). <br>
Here is a screenshot ![screenshot](example_template.png) of a template example.
(Fun Fact: The screenshot above weighs more than the entire compiled shell :O)
