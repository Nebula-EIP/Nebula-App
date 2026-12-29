/**
 * @file translator.hpp
 * @brief Header file for the Translator class,
 * which provides internationalization (i18n)
 * support by loading translation files and
 * translating keys into localized strings.
 *
 * @author Created by NathanBezard
 * @date Created on 29-12-2026
 */

#pragma once

#include <cstddef>
#include <filesystem>
#include <format>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace i18n {

struct LanguageInfo {
    std::string code_;  // "fr" (file name without extension)
    std::string name_;  // "Français" (key meta.name of the file)
};

class Translator {
   public:
    static Translator &GetInstance();

    // Folder containing the running executable (empty if it cannot be found).
    static std::filesystem::path ExecutableDirectory();

    // Reads every *.yaml / *.yml of the folder. Returns the number of
    // languages found.
    std::size_t LoadDirectory(const std::filesystem::path &folder);

    // Loads "<executable folder>/<folder>", whatever the working directory.
    std::size_t LoadNextToExecutable(const std::string &folder = "locales");

    // False if the language does not exist (the current one is kept).
    bool SetLanguage(const std::string &code);
    const std::string &CurrentLanguage() const { return current_; }
    const std::vector<LanguageInfo> &Languages() const { return languages_; }

    // current language -> fallback language -> the key itself.
    std::string Translate(std::string_view key) const;

    template <typename... Args>
    std::string Translate(std::string_view key, const Args &...args) const {
        const std::string kText = Translate(key);
        try {
            return std::vformat(kText, std::make_format_args(args...));
        } catch (const std::format_error &) {
            return kText;
        }
    }

    // The translation if there is one, otherwise `default_text` (never the
    // key). For names that come from modules.
    std::string TranslateOr(std::string_view key,
                            std::string_view default_text) const;

   private:
    using Table = std::unordered_map<std::string, std::string>;

    static bool ParseFile(const std::filesystem::path &path, Table &out);
    const std::string *Find(const std::string &lang,
                            std::string_view key) const;

    std::unordered_map<std::string, Table> tables_;
    std::vector<LanguageInfo> languages_;
    std::string current_;
    std::string fallback_ = "en";
};

// Shortcut: i18n::Tr("menu.file")
template <typename... Args>
std::string Tr(std::string_view key, const Args &...args) {
    return Translator::GetInstance().Translate(key, args...);
}

// Names coming from modules (nodes, categories, pins...): key
// "<scope>.<name>", and the name itself when there is no translation.
inline std::string TrName(std::string_view scope, const std::string &name) {
    return Translator::GetInstance().TranslateOr(
        std::string(scope) + "." + name, name);
}

}  // namespace i18n