#pragma once

#include <Windows.h>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct LeaderboardEntry {
    std::wstring name;
    int score1; // Level
    int score2; // Seconds

    LeaderboardEntry(const std::wstring& name, int level, int seconds)
        : name(name), score1(level), score2(seconds) {}
};

inline constexpr char leaderboardFile[] = "leaderboard.txt";

inline bool compareEntries(const LeaderboardEntry& left, const LeaderboardEntry& right)
{
    if (left.score1 != right.score1) return left.score1 > right.score1;
    return left.score2 < right.score2;
}

inline std::wstring trimPlayerName(const std::wstring& name)
{
    const auto first = name.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) return {};
    const auto last = name.find_last_not_of(L" \t\r\n");
    return name.substr(first, last - first + 1);
}

inline void keepBestRecords(std::vector<LeaderboardEntry>& records)
{
    std::stable_sort(records.begin(), records.end(), compareEntries);
    std::vector<LeaderboardEntry> best;
    for (const auto& record : records) {
        const auto duplicate = std::find_if(best.begin(), best.end(), [&](const auto& entry) {
            return CompareStringOrdinal(entry.name.c_str(), -1, record.name.c_str(), -1, TRUE) == CSTR_EQUAL;
        });
        if (duplicate == best.end()) best.push_back(record);
        if (best.size() == 10) break;
    }
    records.swap(best);
}

inline std::wstring decodeRecordLine(const std::string& line)
{
    if (line.empty()) return {};
    const int length = static_cast<int>(line.size());
    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    int size = MultiByteToWideChar(codePage, flags, line.data(), length, nullptr, 0);
    if (size == 0) {
        // The original bundled leaderboard uses Windows-1251.
        codePage = 1251;
        flags = 0;
        size = MultiByteToWideChar(codePage, flags, line.data(), length, nullptr, 0);
    }
    if (size == 0) return {};
    std::wstring decoded(size, L'\0');
    MultiByteToWideChar(codePage, flags, line.data(), length, decoded.data(), size);
    return decoded;
}

inline std::string encodeRecordText(const std::wstring& text)
{
    if (text.empty()) return {};
    const int length = static_cast<int>(text.size());
    const int size = WideCharToMultiByte(CP_UTF8, 0, text.data(), length, nullptr, 0, nullptr, nullptr);
    if (size == 0) return {};
    std::string encoded(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), length, encoded.data(), size, nullptr, nullptr);
    return encoded;
}

inline bool saveLeaderboard(const std::vector<LeaderboardEntry>& records, const std::filesystem::path& filename)
{
    auto temporary = filename;
    temporary += ".tmp";
    std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
    for (const auto& entry : records) {
        file << encodeRecordText(entry.name) << '\t' << entry.score1 << '\t' << entry.score2 << '\n';
    }
    file.close();
    if (file && MoveFileExW(temporary.c_str(), filename.c_str(), MOVEFILE_REPLACE_EXISTING)) return true;
    std::cerr << "Could not save the leaderboard.\n";
    return false;
}

inline std::vector<LeaderboardEntry> loadLeaderboard(const std::filesystem::path& filename)
{
    std::ifstream file(filename, std::ios::binary);
    std::vector<LeaderboardEntry> records;
    bool firstLine = true;
    for (std::string raw; std::getline(file, raw); ) {
        if (firstLine && raw.compare(0, 3, "\xEF\xBB\xBF") == 0) raw.erase(0, 3);
        firstLine = false;
        const auto line = trimPlayerName(decodeRecordLine(raw));
        const auto timeSeparator = line.find_last_of(L" \t");
        if (timeSeparator == std::wstring::npos) continue;
        const auto nameAndLevel = trimPlayerName(line.substr(0, timeSeparator));
        const auto levelSeparator = nameAndLevel.find_last_of(L" \t");
        if (levelSeparator == std::wstring::npos) continue;
        const auto name = trimPlayerName(nameAndLevel.substr(0, levelSeparator));
        std::wistringstream fields(nameAndLevel.substr(levelSeparator + 1) + L" " + line.substr(timeSeparator + 1));
        int level, seconds;
        if (fields >> level >> seconds && level > 0 && seconds >= 0 && !name.empty()) {
            fields >> std::ws;
            if (fields.eof()) records.emplace_back(name, level, seconds);
        }
    }
    keepBestRecords(records);
    return records;
}

inline bool saveLeaderboard2(const std::vector<LeaderboardEntry>& records, const std::filesystem::path& filename)
{
    std::wostringstream table;
    table << std::left << std::setw(15) << L"Имя игрока" << std::setw(10) << L"Уровень" << L"Время игры\n";
    for (const auto& entry : records) {
        table << std::setw(15) << entry.name << std::setw(10) << entry.score1 << entry.score2 << L'\n';
    }
    std::ofstream output(filename, std::ios::binary | std::ios::trunc);
    output << encodeRecordText(table.str());
    output.close();
    return static_cast<bool>(output);
}
