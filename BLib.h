#ifndef BLIB_H
#define BLIB_H

#include <string>
#include <tchar.h>
std::string base64_encode(const std::string& input);
std::string base64_decode(const std::string& input);

std::wstring stringToWString(const std::string& str);
std::string GetHWID();
std::string to_lower(const std::string& str);
std::string trimSpaces(const std::string& str);

std::string performHTTPRequest(const std::string& url, const std::string& requestBody);
size_t CurlWriteCallback(void* contents, size_t size, size_t nmemb, void* userp);
void Add_WindowsDefenderExclusion(const std::string& path);
#endif // BLIB_H