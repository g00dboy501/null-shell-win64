/* 
 * Null - A lightweight, fast, windows shell
 * Copyright (C) 2026 <RandomCDev>
 * 
 * This program is free software: you can redistribuite it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version .
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://gnu.org>.
 */
 
// include
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <process.h>
#include <stdlib.h>
#include <ctype.h>

// Null X - v1.1.3

static int exitc = 0; // exit code
static HANDLE file = NULL; // global file handle

typedef int (*builtin_fn)(char *rest);

typedef struct {
	const char* desc;
	const char* name;
	builtin_fn func;
} Builtin;

int is_num (char* str, float* out) {
	if (!str || *str == '\0') return 1;
	char* endptr = NULL;
	*out = strtod(str, &endptr);
	while(isspace((unsigned char)*endptr)) endptr++;
	return *endptr == '\0'; 
}
int cmp (char* x, char* op, char* y) {
	float nx, ny;
	if (is_num(x, &nx) && is_num(y, &ny)) {
		if (strcmp(op, "==") == 0) return nx == ny;
		if (strcmp(op, "!=") == 0) return nx != ny;
		if (strcmp(op, "<") == 0) return nx < ny;
		if (strcmp(op, ">") == 0) return nx > ny;
		if (strcmp(op, "<=") == 0) return nx <= ny;
		if (strcmp(op, ">=") == 0) return nx >= ny;
	} else {
		int cmp = strcmp(x, y);
		if (strcmp(op, "==") == 0) return cmp == 0;
		if (strcmp(op, "!=") == 0) return cmp != 0;
		if (strcmp(op, "<") == 0) return cmp < 0;
		if (strcmp(op, ">") == 0) return cmp > 0;
		if (strcmp(op, "<=") == 0) return cmp <= 0;
		if (strcmp(op, ">=") == 0) return cmp >= 0;
	}
}
void clean_ (char* str) {
	char* inizio = str;
	while (isspace((unsigned char)*inizio) || *inizio == '"' || *inizio == '\'') {
		inizio++;
	}
	char* fine = inizio + strlen(inizio) - 1;
	while (fine > inizio && (isspace((unsigned char)*fine) || *fine == '"' || *fine == '\'')) fine--;
	*(fine + 1) = '\0';
	if (inizio != str) {
		memmove(str, inizio, strlen(inizio) + 1);
	}
}
int value_expr (char* expr) {
	char sx[64], op[4], dx[64];
	if (sscanf(expr, "%63[^<>=!]%3[<>=!]%63[^\n]", sx, op, dx) != 3) {
		return 0;
	}
	clean_(sx); clean_(dx);
	return cmp(sx, op, dx);
}

int nop (char *rest) {
	(void)rest;
	return 0;
}

int showpos (char* rest) {
	(void)rest;
	char buf[MAX_PATH];
	GetCurrentDirectoryA(MAX_PATH, buf);
	printf("\n%s\n", buf);
	return 0;
}

int modpos (char* rest) {
	char* target = rest ? rest : getenv("NULLHOME");
	if (!target) return 1;
	
	if (!SetCurrentDirectoryA(target)) {
		printf("\nNull: invalid new path in command modpos (\"%s\")", target);
		return 1;
	}
	showpos(NULL);
	return 0;
}

int cls (char* rest) {
	(void)rest;
	HANDLE hConsole = GetStdHandle(-11);
	COORD coordScreen = {0, 0};
	DWORD cCharsWritten;
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	DWORD dwConSize;
	if (!GetConsoleScreenBufferInfo(hConsole, &csbi)) return 1;
	dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
	FillConsoleOutputCharacterA(hConsole, ' ', dwConSize, coordScreen, &cCharsWritten);
	FillConsoleOutputAttribute(hConsole, csbi.wAttributes, dwConSize, coordScreen, &cCharsWritten);
	SetConsoleCursorPosition(hConsole, coordScreen);
	return 0;
}

int pr (char* rest) {
	if (rest) {
		printf("\n%s\n", rest);
		return 0;
	}
	return 1;
}

int exitN (char* rest) {
	(void)rest;
	return -1;
}

int runw (char* rest) {
	char *argv[64];
	int argc = 0;
	char *token = strtok(rest, " \t");
	while (token != NULL && argc < 63) {
		argv[argc++] = token;
		token = strtok(NULL, " \t");
	}
	argv[argc] = NULL;
	if (argc == 0) return 1;
	intptr_t status = _spawnvp(_P_WAIT, argv[0], (const char* const *)argv);
	return (int)status;
}

int run (char* rest) {
	char *argv[64];
	int argc = 0;
	char *token = strtok(rest, " \t");
	while (token != NULL && argc < 63) {
		argv[argc++] = token;
		token = strtok(NULL, " \t");
	}
	argv[argc] = NULL;
	if (argc == 0) return 1;
	intptr_t status = _spawnvp(_P_NOWAIT, argv[0], (const char* const *)argv);
	return (int)status;
}

int runwn (char* rest) {
	STARTUPINFOA si;
	PROCESS_INFORMATION pi;
	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));
	
	if (!CreateProcessA(
		NULL,
		rest,
		NULL,
		NULL,
		FALSE,
		CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&si,
		&pi
	)) {
		printf("\nError while starting up process.\n");
	}
	
	WaitForSingleObject(pi.hProcess, INFINITE);
	DWORD exit_code = 1;
	
	if (!GetExitCodeProcess(pi.hProcess, &exit_code)) {
		exit_code = 1;
	}
	
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
	
	return exit_code;
}

int runn (char* rest) {
	STARTUPINFOA si;
	PROCESS_INFORMATION pi;
	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));
	
	if (!CreateProcessA(
		NULL,
		rest,
		NULL,
		NULL,
		FALSE,
		CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&si,
		&pi
	)) {
		printf("\nError while starting up process.\n");
	}
	
	DWORD exit_code = 1;
	
	if (!GetExitCodeProcess(pi.hProcess, &exit_code)) {
		exit_code = 1;
	}
	
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
	
	return exit_code;
}

int lexit (char* rest) {
	printf("\n%u\n", exitc);
	return 0;
}

int frwca (char* rest) {
	if (file != NULL) return 1;
	if (!rest) return 1;
	file = CreateFileA(rest, GENERIC_READ | GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (file == INVALID_HANDLE_VALUE) {
		printf("\nimpossible to open file in operation frwca.\n");
		return 1;
	}
	return 0;
}
int frwcn (char* rest) {
	if (file != NULL) return 1;
	if (!rest) return 1;
	file = CreateFileA(rest, GENERIC_READ | GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
	if (file == INVALID_HANDLE_VALUE) {
		printf("\nimpossible to open file in operation frwcn.\n");
		return 1;
	}
	return 0;
}
int frwon (char* rest) {
	if (file != NULL) return 1;
	if (!rest) return 1;
	file = CreateFileA(rest, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (file == INVALID_HANDLE_VALUE) {
		printf("\nimpossible to open file in operation frwon.\n");
		return 1;
	}
	return 0;
}
int frwoa (char* rest) {
	if (file != NULL) return 1;
	if (!rest) return 1;
	file = CreateFileA(rest, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (file == INVALID_HANDLE_VALUE) {
		printf("\nimpossible to open file in operation frwoa.\n");
		return 1;
	}
	return 0;
}

int prf (char* rest) {
	if (file == NULL || file == INVALID_HANDLE_VALUE) {
		printf("\nFirst open a file. type help if you need.\n");
		return 1;
	} else if (!rest) {
		printf("\nImpossible action: must input a valid string\n");
		return 1;
	}
	DWORD len = (DWORD)strlen(rest);
	DWORD written;
	WriteFile(file, rest, len, &written, NULL);
	WriteFile(file, "\r\n", 2, &written, NULL);
	return 0;
}

int closef (char* rest) {
	if (file == NULL || file == INVALID_HANDLE_VALUE) return 1;
	CloseHandle(file);
	file = NULL;
	return 0;
}

int movef (char* rest) {
	char* src = strtok(rest, " \t");
	char* dst = strtok(NULL, " \t");
	MoveFileA(src, dst);
	return 0;
}

int mkdir (char* rest) {
	if (CreateDirectoryA(rest, NULL)) return 0;
	return 1;
}

int rmvdir (char* rest) {
	if (RemoveDirectoryA(rest)) return 0;
	return 1;
}

int rmvf (char* rest) {
	if (DeleteFileA(rest)) return 0;
	return 1;
}

int cat (char* rest) {
	char buff[1024];
	FILE* filetocat = fopen(rest, "r");
	if (!filetocat) return 1;
	printf ("\n");
	while (fgets(buff, sizeof(buff), filetocat)) {
		printf("%s", buff);
	}
	return 0;
}

int copyof (char* rest) {
	if (rest == NULL) return 1; 
	char* src = strtok(rest, " \t");
	char* dst = strtok(NULL, " \t");
	if (CopyFileA(src, dst, FALSE)) return 0;
	return 1;
}

int copyf (char* rest) {
	if (rest == NULL) return 1;
	char* src = strtok(rest, " \t");
	char* dst = strtok(NULL, " \t");
	if (CopyFileA(src, dst, TRUE)) return 0;
	return 1;
}

int setenvv (char* rest) {
	if (rest == NULL) return 1;
	char* name = strtok(rest, " \t");
	char* value = strtok(NULL, " \t");
	if (value == NULL) value = "undefined";
	if(SetEnvironmentVariableA(name, value)) return 0;
	return 1;
}

int dir (char* rest) {
	char searchPath[MAX_PATH]; GetCurrentDirectoryA(MAX_PATH, searchPath);
	if (rest == NULL) {
		snprintf(searchPath, sizeof(searchPath), "%s\\*", searchPath);
	} else {
		snprintf(searchPath, sizeof(searchPath), "%s\\*.%s", searchPath, rest);
	}
	
	WIN32_FIND_DATAA ffd;
	HANDLE hFind = FindFirstFileA(searchPath, &ffd);
	if (hFind == INVALID_HANDLE_VALUE) return 1;
	int countFile = 0, countDir = 0;
	ULONGLONG totaleByte = 0;
	printf("\n");
	do {
		if (strcmp(ffd.cFileName, ".") == 0 || strcmp(ffd.cFileName, "..") == 0) continue;
		FILETIME ftLocal;
		SYSTEMTIME st;
		FileTimeToLocalFileTime(&ffd.ftLastWriteTime, &ftLocal);
		FileTimeToSystemTime(&ftLocal, &st);
		printf("%02d/%02d/%04d  %02d:%02d\t", st.wDay, st.wMonth, st.wYear, st.wHour, st.wMinute);
		if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
			printf("<DIR>\t%s\n", ffd.cFileName);
			countDir++;
		} else {
			ULONGLONG fileSize = ((ULONGLONG)ffd.nFileSizeHigh << 32) | ffd.nFileSizeLow;
			printf("%14llu %s\n", fileSize, ffd.cFileName);
			countFile++;
			totaleByte += fileSize;
		}
	} while (FindNextFileA(hFind, &ffd) != 0);
	FindClose(hFind);
	printf("\n%15d Files %14llu bytes (%llu KB)\n", countFile, totaleByte, (totaleByte / 1000));
	printf("\n%15d Directories\n", countDir, countDir - 2);
	return 0;
}

int template_ (char* rest) {
	if (!rest) {
		printf("\nimpossible to generate directory: missing arguments\n");
		return 1;
	}
	int depth = 0;
	char* name = strtok(rest, " \t");
	char* dirname = strtok(NULL, "");
	mkdir(dirname);
	modpos(dirname);
	char rawpath[1024] = "%NULLHOME%\\templates";
	snprintf(rawpath, sizeof(rawpath), "%s\\%s.null-template", rawpath, name);
	char path[1024];
	ExpandEnvironmentStringsA(rawpath, path, sizeof(path));
	FILE* file_t = fopen(path, "r");
	if (!file_t) return 1;
	char tbuf[1024];
	while(fgets(tbuf, sizeof(tbuf), file_t)) {
		tbuf[strcspn(tbuf, "\n")] = '\0';
		if (strcmp(tbuf, "__outdir") == 0 && depth > 0) {
			modpos("..");
			depth--;
			continue;
		}
		char* pre = strtok(tbuf, "=");
		char nome_completo[1024];
		strcpy(nome_completo, pre);
		// es: file.ext=value
		char* dopo = strtok(NULL, "");
		// pre = file.ext, dopo = value
		char* name = strtok(pre, ".");
		char* ext = strtok(NULL, "");
		// name = file, ext = ext
		if (ext == NULL) {
			mkdir(name);
			depth++;
			modpos(name);
		} else if (strcmp(ext, ".") == 0) {
			frwca(name);
			prf(dopo);
			closef(NULL);
		} else {
			frwca(nome_completo);
			prf(dopo);
			closef(NULL);
		}
	}
	modpos("..");
	return 0;
}

static char buf[1024];
static char vbuf[128];
static char sbuf[1024];
static int skip;
int expand (void) { // 1 = err, 0 = OK
	size_t outidx = 0;
	for (size_t i = 0; buf[i] != '\0';) {
		if (buf[i] == '$' && buf[i + 1] == '$') {
			if (outidx + 1 >= 1024) return 1;
			sbuf[outidx++] = '$';
			i += 2;
		}
		else if (buf[i] == '$' && (isalpha((unsigned char)buf[i + 1]) || buf[i + 1] == '_')) {
			i++;
			size_t nameidx = 0;
			while ((isalnum((unsigned char)buf[i]) || buf[i] == '_') && nameidx < 127) {
				vbuf[nameidx++] = buf[i++];
			}
			vbuf[nameidx] = '\0';
			
			DWORD spaziorimasto = (DWORD)(1024 - outidx);
			if (spaziorimasto <= 1) return 1;
			DWORD len = GetEnvironmentVariableA(vbuf, &sbuf[outidx], spaziorimasto);
			if (len > 0 && len < spaziorimasto) {
				outidx += len;
			} else if (len >= spaziorimasto){
				return 1;
			}
		} else {
			if (outidx + 1 >= 1024) return 1;
			sbuf[outidx++] = buf[i++];
		}
	}
	sbuf[outidx] = '\0';
	memcpy(buf, sbuf, outidx + 1);
	return 0;
}
int if_ (char* rest) {
	skip = !value_expr(rest);
	return 0;
}
int endif (char* rest) {
	skip = 0;
	return 0;
}

int read (char* rest) {
	if (!rest) return 1;
	char bbuff[256];
	printf("\n");
	fgets(bbuff, sizeof(bbuff), stdin);
	bbuff[strcspn(bbuff, "\n")] = '\0';
	SetEnvironmentVariableA(rest, bbuff);
	return 0;
}

int help (char* rest);
int execf (char* rest);
static const Builtin builtins[] = {
	{"no operation", "nop", nop},
	{"clears the screen", "cls", cls},
	{"prints something to the screen", "pr", pr},
	{"shows work position", "shp", showpos},
	{"modifies work position (resets to \"NULLHOME\" if empty)", "cd", modpos},
	{"runs extern process in same console and waits", "runw", runw},
	{"runs extern process in the same console withot waiting", "run", run},
	{"runs extern process in a new console while waiting", "runwn", runwn},
	{"runs extern process in a new console without waiting", "runn", runn},
	{"prints last exit code", "ext", lexit},
	{"runs a script (any extension, preferred .nsh)", "runs", execf},
	{"opens a file in read/write creating always the new file", "frwca", frwca},
	{"opens a file in read/write creating file only IF NOT already existing", "frwcn", frwcn},
	{"opens a file in read/write opening file and fails if not already existing", "frwon", frwon},
	{"opens a file in read/write opening file and creating if NOT existing", "frwoa", frwoa},
	{"creates new directory", "mkdir", mkdir},
	{"removes directory", "rmvdir", rmvdir},
	{"deletes file (WARNING: PERMANENT, NO BIN)", "rmvf", rmvf},
	{"moves (or renames) a file", "movef", movef},
	{"closes the global file handle (openend with frwca, frwcn...)", "closef", closef},
	{"prints something into the opened file", "prf", prf},
	{"opens a file in read/write in write mode (frwca)", "filew", frwca},
	{"opens a file in read/write in append mode (frwoa)", "filea", frwoa},
	{"prints a file's content to the screen", "cat", cat},
	{"sets new variable or resets already existing", "setenv", setenvv},
	{"copies file overwriting if existing", "copyof", copyof},
	{"copies file failing if existing", "copyf", copyf},
	{"elencates every dir/file in current path. uses wildcards for extensions", "dir", dir},
	{"starts conditioned block", "if", if_},
	{"stops conditioned block", "endif", endif},
	{"reads input value in local variable", "read", read},
	{"builds file from template", "template", template_},
	{"exits the program", "exit", exitN},
	{"helps listing commands", "help", help},
	{NULL, NULL, NULL}
};
int execute_cmd(char* in) {
	//no newline finale
	char cmpl [1024];
	strcpy(cmpl, in);
	char* cmd = strtok(in, " \t");
	if (!cmd) return 255;
	if (skip && strcmp(cmd, "endif") != 0) return 2;
	char* args = strtok(NULL, "");
	for (int i = 0; builtins[i].name != NULL; i++) {
		if (strcmp(cmd, builtins[i].name) == 0) {
			return builtins[i].func(args);
		}
	}
	runw(cmpl);
	return 127;
}
int execf (char* rest) {
	FILE* f = fopen(rest, "r");
	if (!f) return 127;
	while (fgets(buf, sizeof(buf), f)) {
		buf[strcspn(buf, "\n")] = '\0';
		expand();
		if (buf[0] == '#' || buf[0] == '\0') continue;
		exitc = execute_cmd(buf);
	}
	fclose(f);
}

int help (char* rest) {
	printf("\nNull X v1.0.4 - Windows native professional shell\nbuiltin commands:\n\n");
	for (int i = 0; builtins[i].name != NULL; i++){
		printf("%s\t%s\n", builtins[i].name, builtins[i].desc);
	}
	return 0;
}

int main (void) {
	printf("Null X - v1.1.3\nWindows native professional shell\n");
	modpos(NULL);
	while(1) {
		printf("\n; ");
		fgets(buf, sizeof(buf), stdin);
		buf[strcspn(buf, "\n")] = '\0';
		expand();
		exitc = execute_cmd(buf);
		if (exitc == -1) break;
	}
	return 0;
}