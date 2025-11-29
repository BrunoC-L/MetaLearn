#pragma once
#include <algorithm>
#include <unordered_map>
#include <iostream>

#include "../../overload.hpp"

inline std::string str_tolower(const std::string_view& s)
{
    std::string res{ s };
    std::transform(res.begin(), res.end(), res.begin(),
        [](unsigned char c) { return std::tolower(c); }
    );
    return res;
}

inline std::vector<std::string> split(const std::string_view& input) {
    std::vector<std::string> tokens{};
    size_t start = 0;

    while (start < input.size()) {
        while (start < input.size() && input[start] == ' ')
            ++start;
        if (start >= input.size())
            break;

        size_t end = start;
        while (end < input.size() && input[end] != ' ')
            ++end;

        tokens.push_back(str_tolower(input.substr(start, end - start)));
        start = end;
    }

    return tokens;
}

inline std::vector<std::vector<mot_français>> parse_french_text(
    const std::unordered_map<std::string, std::vector<mot_français>>& dictionary,
    const std::string_view& input
) {
    std::vector<std::string> tokens = split(input);

    std::vector<std::vector<mot_français>> res{};

    for (const auto& word : tokens) {
        if (!dictionary.contains(word))
            throw std::runtime_error("Missing word " + word);
        res.push_back(dictionary.at(word));
        /*for (const auto& found : dictionary.at(word)) {
            std::visit(
                overload(
                    [&](const nom_commun_français& e) {
                        std::cout << word << " est un nom_commun_français\n";
                    },
                    [&](const verbe_français_infinitif& e) {
                        std::cout << word << " est un verbe_français_infinitif\n";
                    },
                    [&](const instance_de_verbe_conjugué_français& e) {
                        std::cout << word << " est un instance_de_verbe_conjugué_français\n";
                    },
                    [&](const adjectif_possessif& e) {
                        std::cout << word << " est un adjectif_possessif\n";
                    }
                ),
                found.value
            );
        }*/
    }
	return res;
}
