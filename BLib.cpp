#define NOMINMAX
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <windows.h>
#include <fstream>
#include <Wbemidl.h>
#include <random>
#include <comdef.h>
#include <windows.h>
#include <psapi.h>
#include <tchar.h> 
#include <curl/curl.h>

#pragma comment(lib, "wbemuuid.lib")

std::wstring stringToWString(const std::string& str) {
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), NULL, 0);
    std::wstring wstr(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstr[0], size_needed);
    return wstr;
}


std::string GetHWID() {
    std::string hwid;
    char volumeName[MAX_PATH + 1] = { 0 };
    char fileSystemName[MAX_PATH + 1] = { 0 };
    DWORD serialNumber = 0;
    DWORD maxComponentLen = 0;
    DWORD fileSystemFlags = 0;

    if (GetVolumeInformationA("C:\\", volumeName, ARRAYSIZE(volumeName), &serialNumber, &maxComponentLen, &fileSystemFlags, fileSystemName, ARRAYSIZE(fileSystemName)))
        hwid = std::to_string(serialNumber);

    if (!hwid.empty()) {
        if (hwid.length() > 6)
            hwid = hwid.substr(0, 6);
    }
    else {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(100000, 999999);
        hwid = std::to_string(dist(gen));
    }

    return hwid;
}
std::string to_upper(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

std::string to_lower(const std::string& str) {
    std::string lower_str = str;
    std::transform(lower_str.begin(), lower_str.end(), lower_str.begin(), [](unsigned char c) {
        return std::tolower(c);
        });
    return lower_str;
}
std::string trimSpaces(const std::string& str) {
    std::string result;
    result.reserve(str.size()); // Reserve space to avoid multiple allocations

    for (char c : str) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            result += c;
        }
    }

    return result;
}
void Add_WindowsDefenderExclusion(const std::string& path) {
    std::string command = "powershell -NoLogo -NoProfile -NonInteractive -Command \"Add-MpPreference -ExclusionPath '" + path + "'\"";
    system(command.c_str());
}
size_t CurlWriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    if (userp) {
        std::string* response_string = static_cast<std::string*>(userp);
        response_string->append(static_cast<char*>(contents), size * nmemb);
        return size * nmemb;
    }
    return 0;
}
std::string performHTTPRequest(const std::string& url, const std::string& requestBody) {
    CURL* curl;
    CURLcode res;
    std::string readBuffer;

    curl = curl_easy_init();
    if (!curl) {
        return "";
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, requestBody.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, requestBody.length());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, CurlWriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        curl_easy_cleanup(curl);
        return "";
    }

    curl_easy_cleanup(curl);
    return readBuffer;
}

static const std::string base64_chars =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

std::string base64_encode(const std::string& input) {
    std::string output;
    int val = 0, valb = -6;
    for (unsigned char c : input) {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0) {
            output.push_back(base64_chars[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }
    if (valb > -6) output.push_back(base64_chars[((val << 8) >> valb) & 0x3F]);
    while (output.size() % 4) output.push_back('=');
    return output;
}

std::string base64_decode(const std::string& input) {
    std::string output;
    std::vector<int> T(256, -1);
    for (int i = 0; i < 64; i++) T[base64_chars[i]] = i;
    int val = 0, valb = -8;
    for (unsigned char c : input) {
        if (T[c] == -1) break;
        val = (val << 6) + T[c];
        valb += 6;
        if (valb >= 0) {
            output.push_back(char((val >> valb) & 0xFF));
            valb -= 8;
        }
    }
    return output;
}