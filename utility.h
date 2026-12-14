#ifndef MYCTRL_UTILITY
#define MYCTRL_UTILITY
#include <string>
#include <filesystem>
#include <iostream>


namespace fs = std::filesystem;

bool file_exists(const char * filename);
int gotoxy(int x, int y);
int clearscreen();
int getuserhomedir(char *homedir);
int check_zerro_bytes_file(char *filename);
unsigned int hourtounixtime(int hour);
int write_logfile(FILE *fhandler,char *logentry);
bool directory_empty(char *path);
char *b64_encode(const unsigned char *in, size_t len);
unsigned int countEntriesInDir(const char* dirname);
bool do_system_call(std::string cmd);
bool do_system_call_with_timeout(const std::string& cmd, std::string& output, int timeout_seconds);
int findcoverfile(char *path,char *fundetnavn);
std::string findcover(const fs::path& directory);
std::string getClipboardText();                                                     // get text from clipboard

#endif
