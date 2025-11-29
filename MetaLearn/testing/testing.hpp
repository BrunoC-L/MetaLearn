#pragma once
#include <vector>
#include <fstream>
#include <unordered_map>

#include "../translate.hpp"

bool test(
	const std::unordered_map<std::string, std::vector<mot_français>>& dictionary,
	const std::map<mot_français, std::vector<english_word>>& translation_dictionary,
	const texte_français& input,
	const english_text& expected
) {
	auto output = translate(dictionary, translation_dictionary, input);
	if (output == expected)
		return true;
	else {
		std::cout <<	"Test failed\n"
						"input was:    \"" << input.value << "\"\n"
						"output was:   \"" << output.value << "\"\n"
						"expected was: \"" << expected.value << "\"\n";
		return false;
	}
}

bool test(
	const std::map<mot_français, std::vector<english_word>>& translation_dictionary,
	const std::vector<verbe_français>& verbes_français,
	const std::vector<nom_commun_français>& noms_communs_français,
	const std::vector<adjectif_possessif>& adjectifs_possessifs
) {
	std::unordered_map<std::string, std::vector<mot_français>> dictionary{};

	for (const auto& e : noms_communs_français)
		dictionary[e.mot].push_back({ e });

	for (const auto& e : adjectifs_possessifs)
		dictionary[e.mot].push_back({ e });

	for (const auto& verb : verbes_français) {
		dictionary[verb.infinitif].push_back({ verbe_français_infinitif{ verb.infinitif } });
		for (int i = 0; i < personne_max; ++i)
			for (int j = 0; j < temps_max; ++j)
				dictionary[verb.conjugaisons[i * temps_max + j]].push_back({ instance_de_verbe_conjugué_français{
					std::reference_wrapper{ verb },
					i,
					j
				} });
	}


	bool res = true;
	res &= test(
		dictionary,
		translation_dictionary,
		texte_français{
			"J'aime mon chien"
		},
		english_text{
			"I love my dog"
		}
	);
	res &= test(
		dictionary,
		translation_dictionary,
		texte_français{
			"J'aime mon chat"
		},
		english_text{
			"I love my cat"
		}
	);
	res &= test(
		dictionary,
		translation_dictionary,
		texte_français{
			"J'ai mon chat"
		},
		english_text{
			"I have my cat"
		}
	);
	res &= test(
		dictionary,
		translation_dictionary,
		texte_français{
			"J'ai mon chat"
		},
		english_text{
			"I have my cat"
		}
	);

	return res;
}
