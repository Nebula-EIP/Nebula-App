/**
 * @file translator.cpp
 * @brief Implementation of the Translator class,
 * which provides internationalization (i18n)
 *
 * @author Created by NathanBezard
 * @date Created on 28-11-2026
 */

#include "i18n/translator.hpp"

#include <algorithm>
#include <fstream>

namespace i18n {

namespace {

std::string Trim(std::string_view s) {
    const auto kFirst = s.find_first_not_of(" \t");
    if (kFirst == std::string_view::npos) return {};
    const auto kLast = s.find_last_not_of(" \t");
    return std::string(s.substr(kFirst, kLast - kFirst + 1));
}

std::string ParseValue(std::string value) {
    value = Trim(value);
    if (value.size() >= 2 && value.front() == '"') {
        // Double quotes: find the closing quote, handle escapes.
        std::string out;
        for (std::size_t i = 1; i < value.size(); ++i) {
            const char kC = value[i];
            if (kC == '\\' && i + 1 < value.size()) {
                const char kN = value[++i];
                out += (kN == 'n') ? '\n' : (kN == 't') ? '\t' : kN;
            } else if (kC == '"') {
                break;
            } else {
                out += kC;
            }
        }
        return out;
    }
    if (value.size() >= 2 && value.front() == '\'') {
        const auto kEnd = value.find('\'', 1);
        return value.substr(1, kEnd == std::string::npos ? kEnd : kEnd - 1);
    }
    // Plain scalar: drop a trailing " # comment".
    if (const auto kHash = value.find(" #"); kHash != std::string::npos) {
        value = Trim(value.substr(0, kHash));
    }
    return value;
}

}  // namespace

Translator &Translator::GetInstance() {
    static Translator instance;
    return instance;
}

// Supports nested keys by indentation:
//   menu:
//     file: "Fichier"      -> "menu.file"
bool Translator::ParseFile(const std::filesystem::path &path, Table &out) {
    std::ifstream file(path);
    if (!file) return false;

    std::vector<std::pair<std::size_t, std::string>> parents;
    std::string line;
    bool first_line = true;
    while (std::getline(file, line)) {
        if (first_line && line.starts_with("\xEF\xBB\xBF")) line.erase(0, 3);
        first_line = false;
        if (!line.empty() && line.back() == '\r') line.pop_back();

        const auto kIndent = line.find_first_not_of(' ');
        if (kIndent == std::string::npos || line[kIndent] == '#') continue;

        const auto kColon = line.find(':', kIndent);
        if (kColon == std::string::npos) continue;

        std::string key = Trim(line.substr(kIndent, kColon - kIndent));
        const std::string kValue = Trim(line.substr(kColon + 1));

        while (!parents.empty() && parents.back().first >= kIndent) {
            parents.pop_back();
        }
        if (kValue.empty()) {
            parents.emplace_back(kIndent, std::move(key));
            continue;
        }
        std::string full;
        for (const auto &[level, name] : parents) {
            (void)level;
            full += name + '.';
        }
        full += key;
        out[full] = ParseValue(kValue);
    }
    return true;
}

std::size_t Translator::LoadDirectory(const std::filesystem::path &folder) {
    tables_.clear();
    languages_.clear();

    std::error_code error;
    for (const auto &entry :
         std::filesystem::directory_iterator(folder, error)) {
        if (!entry.is_regular_file()) continue;
        const auto kExt = entry.path().extension().string();
        if (kExt != ".yaml" && kExt != ".yml") continue;

        Table table;
        if (!ParseFile(entry.path(), table)) continue;

        const std::string kCode = entry.path().stem().string();
        const auto kName = table.find("meta.name");
        languages_.push_back(
            {kCode, kName != table.end() ? kName->second : kCode});
        tables_[kCode] = std::move(table);
    }
    std::sort(languages_.begin(), languages_.end(),
              [](const auto &a, const auto &b) { return a.code_ < b.code_; });

    if (!tables_.contains(current_)) {
        if (tables_.contains(fallback_)) {
            current_ = fallback_;
        } else if (!languages_.empty()) {
            current_ = languages_.front().code_;
        }
    }
    return languages_.size();
}

bool Translator::SetLanguage(const std::string &code) {
    if (!tables_.contains(code)) return false;
    current_ = code;
    return true;
}

const std::string *Translator::Find(const std::string &lang,
                                    std::string_view key) const {
    const auto kTable = tables_.find(lang);
    if (kTable == tables_.end()) return nullptr;
    const auto kIt = kTable->second.find(std::string(key));
    return kIt == kTable->second.end() ? nullptr : &kIt->second;
}

std::string Translator::Translate(std::string_view key) const {
    if (const auto *text = Find(current_, key)) return *text;
    if (const auto *text = Find(fallback_, key)) return *text;
    return std::string(key);  // Missing key: visible in the UI, easy to spot.
}

}  // namespace i18n