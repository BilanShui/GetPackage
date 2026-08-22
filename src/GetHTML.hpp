#pragma once
#include <string>
#include <fstream>
#include <regex>
#include <iostream>

class PackageInfo {
private:
    std::string downloadUrl;
    std::string announcement;
    double version;

    std::string extractNoteContent(const std::string& html) {
        std::regex htmlRegex("html_content\":\"([^\"]*)\"");
        std::smatch match;
        if (std::regex_search(html, match, htmlRegex)) {
            return decodeUnicode(match[1].str());
        }
        return "";
    }

    std::string decodeUnicode(const std::string& str) {
        std::string result;
        for (size_t i = 0; i < str.length(); ++i) {
            if (str[i] == '\\' && i + 5 < str.length() && str[i+1] == 'u') {
                std::string hex = str.substr(i+2, 4);
                char code = static_cast<char>(std::stoi(hex, nullptr, 16));
                result += code;
                i += 5;
            } else if (str[i] == '\\' && i + 1 < str.length() && str[i+1] == 'u') {
                continue;
            } else {
                result += str[i];
            }
        }
        size_t pos;
        while ((pos = result.find("&nbsp;")) != std::string::npos) {
            result.replace(pos, 6, " ");
        }
        while ((pos = result.find("&lt;")) != std::string::npos) {
            result.replace(pos, 4, "<");
        }
        while ((pos = result.find("&gt;")) != std::string::npos) {
            result.replace(pos, 4, ">");
        }
        while ((pos = result.find("&amp;")) != std::string::npos) {
            result.replace(pos, 5, "&");
        }
        while ((pos = result.find("\\u003C")) != std::string::npos) {
            result.replace(pos, 6, "<");
        }
        while ((pos = result.find("\\u003E")) != std::string::npos) {
            result.replace(pos, 6, ">");
        }
        while ((pos = result.find("\\u002F")) != std::string::npos) {
            result.replace(pos, 6, "/");
        }
        return result;
    }

public:
    PackageInfo() : version(0.0) {}

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        std::string content((std::istreambuf_iterator<char>(file)),
                            std::istreambuf_iterator<char>());
        file.close();

        std::string note = extractNoteContent(content);
        if (note.empty()) {
            return false;
        }

        std::regex downloadRegex("下载\\[([^\\]]+)\\]");
        std::regex announceRegex("公告\\[([^\\]]+)\\]");
        std::regex versionRegex("版本\\[([0-9.]+)\\]");

        std::smatch match;

        if (std::regex_search(note, match, downloadRegex)) {
            downloadUrl = match[1].str();
        }

        if (std::regex_search(note, match, announceRegex)) {
            announcement = match[1].str();
        }

        if (std::regex_search(note, match, versionRegex)) {
            version = std::stod(match[1].str());
        }

        return true;
    }

    std::string getDownloadUrl() const { return downloadUrl; }
    std::string getAnnouncement() const { return announcement; }
    double getVersion() const { return version; }

    void print() const {
        std::cout << announcement << std::endl;
        std::cout << "当前版本 = " << version << std::endl;
    }
};