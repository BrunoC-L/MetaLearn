#pragma once
#include <unordered_map>
#include <map>

#include "model/model.hpp"
#include "model/parsing/parsing.hpp"

struct texte_français {
	std::string value;
	auto operator<=>(const texte_français&) const = default;
};

struct english_text {
	std::string value;
	auto operator<=>(const english_text&) const = default;
};

struct pattern {
	std::vector<type_de_mot_français> pattern;
	std::vector<int> reverse_mapping_vers_anglais;
};

inline bool matches(const pattern& p, const std::vector<std::vector<mot_français>>& input) {
	if (p.pattern.size() != input.size())
		return false;
	for (int i = 0; i < p.pattern.size(); ++i) {
		if (input.at(i).size() != 1)
			throw;
		// assumes the enum class integer conversion lines up with the std::variant union index
		if (int(p.pattern.at(i)) != input.at(i).at(0).value.index())
			return false;
	}
	return true;
}

inline std::vector<english_word> pattern_match_french_to_english(
	const std::unordered_map<std::string, std::vector<mot_français>>& dictionary,
	const std::map<mot_français, std::vector<english_word>>& translation_dictionary,
	const std::vector<std::vector<mot_français>>& input
) {
	std::vector<pattern> patterns;
	patterns.push_back(pattern{
		// J'aime mon chien
		.pattern = { type_de_mot_français::instance_de_verbe_conjugué, type_de_mot_français::adjectif_possessif, type_de_mot_français::nom_commun },
		.reverse_mapping_vers_anglais = { 0, 1, 2 }
	});
	int match = -1;
	for (int i = 0; i < patterns.size(); ++i) {
		if (matches(patterns.at(i), input)) {
			if (match == -1)
				match = i;
			else {
				std::cout << "Double match patterns " << match << " and " << i << " for sentence";
				throw std::runtime_error("Double match patterns " + std::to_string(match) + " and " + std::to_string(i) + " for sentence");
			}
		}
	}

	if (match == -1) {
		std::cout << "No pattern matched sentence";
		throw std::runtime_error("No pattern matched sentence");
	}

	pattern& p = patterns.at(match);

	std::vector<english_word> res{};

	for (int i = 0; i < p.pattern.size(); ++i) {
		int french_word_index = p.reverse_mapping_vers_anglais.at(i);
		if (input.at(french_word_index).size() != 1)
			throw;
		const auto& mot_francais_origine = input.at(french_word_index).at(0);
		if (!translation_dictionary.contains(mot_francais_origine))
			throw;
		res.push_back(translation_dictionary.at(mot_francais_origine).at(0));
	}

	return res;
}

inline english_text to_english_text(const english_word& word) {
	return std::visit(
		overload(
			[&](const english_noun& e) -> english_text {
				return { e.word };
			},
			[&](const english_infinitive_verb& e) -> english_text {
				return { e.infinitif };
			},
			[&](const instance_of_english_conjugated_verb& e) -> english_text {
				return { e.verb.get().conjugations[e.person * tense_max + e.tense] };
			},
			[&](const english_possessive_adjective& e) -> english_text {
				return { e.word };
			}
		),
		word.value
	);
}

inline english_text translate(
	const std::unordered_map<std::string, std::vector<mot_français>>& dictionary,
	const std::map<mot_français, std::vector<english_word>>& translation_dictionary,
	const texte_français& s
) {
	auto v1 = parse_french_text(dictionary, s.value);
	auto v2 = pattern_match_french_to_english(dictionary, translation_dictionary, v1);

	std::stringstream ss;

	for (const english_word& word : v2)
		ss << to_english_text(word).value << " ";

	std::string res = ss.str();
	res[0] = std::toupper(res[0]);
	res = res.substr(0, res.size() - 1);

	return english_text{ std::move(res) };
}
