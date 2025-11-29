#include <iostream>
#include <vector>
#include <variant>
#include <fstream>
#include <string>

#include "testing/testing.hpp"
#include "file_reading_utils.hpp"

int main(int argc, char** argv) {
	std::string path = [&]() {
		for (int i = 0; i < argc; ++i) {
			std::string_view arg = argv[i];
			if (arg.starts_with("data="))
				return std::string{ arg.substr(5) };
		}
		return std::string{};
	}();

	if (path == "") {
		std::cout << "missing `data=<path>` cli argument";
		return 1;
	}

	std::vector<verbe_français> verbes_français = load_verbes_français(path + "/francais/verbes.txt");
	std::vector<nom_commun_français> noms_communs_français = load_noms_communs_français(path + "/francais/noms_communs.txt");
	std::vector<adjectif_possessif> adjectifs_possessifs = load_adjectifs_possessifs(path + "/francais/adjectifs_possessifs.txt");

	std::vector<english_verb> english_verbs = load_english_verbs(path + "/english/verbs.txt");
	std::vector<english_noun> english_nouns = load_english_nouns(path + "/english/nouns.txt");
	std::vector<english_possessive_adjective> english_possessive_adjectives = load_english_possessive_adjectives(path + "/english/possessive_adjectives.txt");

	std::map<mot_français, std::vector<english_word>> translation_dictionary{};

	translation_dictionary = load_verbs_into_translation_dictionary(
		std::move(translation_dictionary),
		verbes_français,
		english_verbs,
		path + "/french_to_english_verbs.txt"
	);

	translation_dictionary = load_nouns_into_translation_dictionary(
		std::move(translation_dictionary),
		noms_communs_français,
		english_nouns,
		path + "/french_to_english_nouns.txt"
	);

	translation_dictionary = load_possessive_adjectives_into_translation_dictionary(
		std::move(translation_dictionary),
		adjectifs_possessifs,
		english_possessive_adjectives,
		path + "/french_to_english_possessive_adjectives.txt"
	);

	if (test(translation_dictionary, verbes_français, noms_communs_français, adjectifs_possessifs)) {
		std::cout << "tests passed\n";
		return 0;
	}
	else {
		std::cout << "tests failed\n";
		return 1;
	}
}
