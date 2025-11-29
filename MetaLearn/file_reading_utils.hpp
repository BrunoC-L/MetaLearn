#pragma once
#include <iostream>
#include <vector>
#include <variant>
#include <fstream>
#include <string>

#include "model/model.hpp"

std::vector<verbe_français> load_verbes_français(const std::string& path) {
	std::ifstream file{ path };

	std::vector<verbe_français> v{};
	while (true) {
		if (file.eof())
			return v; // if the file has no newline at the end
		verbe_français verbe{ .infinitif = "", .conjugaisons = {} };
		std::getline(file, verbe.infinitif);
		if (verbe.infinitif == "")
			return v; // if the file has a newline, then eof, or 2 newlines in a row after a verb tense
		for (int i = 0; i < sizeof(verbe.conjugaisons) / sizeof(verbe.conjugaisons[0]); ++i)
			std::getline(file, verbe.conjugaisons[i]);
		v.push_back(std::move(verbe));
	}
}

std::map<mot_français, std::vector<english_word>> load_verbs_into_translation_dictionary(
	std::map<mot_français, std::vector<english_word>>&& original,
	const std::vector<verbe_français>& verbes_français,
	const std::vector<english_verb>& english_verbs,
	const std::string& path
) {
	std::ifstream file{ path };
	std::string buffer;

	while (true) {
		if (file.eof())
			return std::move(original); // if the file has no newline at the end
		std::getline(file, buffer);
		if (buffer == "")
			return std::move(original); // if the file has a newline, then eof, or 2 newlines in a row after a verb tense

		std::string fr = buffer.substr(0, buffer.find_first_of(','));
		std::string en = buffer.substr(buffer.find_first_of(',') + 1);

		[&]() {
			for (const auto& vf : verbes_français)
				if (vf.infinitif == fr)
					for (const auto& ev : english_verbs)
						if (ev.infinitive == en) {
							original[mot_français{ verbe_français_infinitif{ vf.infinitif } }]
								.push_back(english_word{ english_infinitive_verb{ ev.infinitive } });
							static_assert(sizeof(vf.conjugaisons) == sizeof(ev.conjugations));
							for (int i = 0; i < personne_max; ++i)
								for (int j = 0; j < temps_max; ++j)
									original[mot_français{ instance_de_verbe_conjugué_français{ vf, i, j } }]
										.push_back(english_word{ instance_of_english_conjugated_verb{ ev, i, j } });
							return;
						}
			throw;
		}();
	}
}

std::map<mot_français, std::vector<english_word>> load_nouns_into_translation_dictionary(
	std::map<mot_français, std::vector<english_word>>&& original,
	const std::vector<nom_commun_français>& noms_communs_français,
	const std::vector<english_noun>& english_nouns,
	const std::string& path
) {
	std::ifstream file{ path };
	std::string buffer;

	while (true) {
		if (file.eof())
			return std::move(original); // if the file has no newline at the end
		std::getline(file, buffer);
		if (buffer == "")
			return std::move(original); // if the file has a newline, then eof, or 2 newlines in a row after a verb tense

		std::string fr = buffer.substr(0, buffer.find_first_of(','));
		std::string en = buffer.substr(buffer.find_first_of(',') + 1);

		[&]() {
			for (const auto& nf : noms_communs_français)
				if (nf.mot == fr)
					for (const auto& ev : english_nouns)
						if (ev.word == en) {
							original[mot_français{ nf }]
								.push_back(english_word{ ev });
							return;
						}
			throw;
		}();
	}
}

std::map<mot_français, std::vector<english_word>> load_possessive_adjectives_into_translation_dictionary(
	std::map<mot_français, std::vector<english_word>>&& original,
	const std::vector<adjectif_possessif>& frs,
	const std::vector<english_possessive_adjective>& ens,
	const std::string& path
) {
	std::ifstream file{ path };
	std::string buffer;

	while (true) {
		if (file.eof())
			return std::move(original); // if the file has no newline at the end
		std::getline(file, buffer);
		if (buffer == "")
			return std::move(original); // if the file has a newline, then eof, or 2 newlines in a row after a verb tense

		std::string fr = buffer.substr(0, buffer.find_first_of(','));
		std::string en = buffer.substr(buffer.find_first_of(',') + 1);

		[&]() {
			for (const auto& nf : frs)
				if (nf.mot == fr)
					for (const auto& ev : ens)
						if (ev.word == en) {
							original[mot_français{ nf }]
								.push_back(english_word{ ev });
							return;
						}
			throw;
			}();
	}
}

std::vector<english_verb> load_english_verbs(const std::string& path) {
	std::ifstream file{ path };

	std::vector<english_verb> v{};
	while (true) {
		if (file.eof())
			return v; // if the file has no newline at the end
		english_verb verb{ .infinitive = "", .conjugations = {} };
		std::getline(file, verb.infinitive);
		if (verb.infinitive == "")
			return v; // if the file has a newline, then eof, or 2 newlines in a row after a verb tense
		for (int i = 0; i < sizeof(verb.conjugations) / sizeof(verb.conjugations[0]); ++i)
			std::getline(file, verb.conjugations[i]);
		v.push_back(std::move(verb));
	}
}

std::vector<nom_commun_français> load_noms_communs_français(const std::string& path) {
	std::ifstream file{ path };
	std::string s;

	std::vector<nom_commun_français> v{};
	while (true) {
		if (file.eof())
			return v; // if the file has no newline at the end
		std::getline(file, s);
		if (s == "")
			return v; // if the file has a newline, then eof, or 2 newlines in a row after a word
		v.emplace_back(s);
	}
}

std::vector<english_noun> load_english_nouns(const std::string& path) {
	std::ifstream file{ path };
	std::string s;

	std::vector<english_noun> v{};
	while (true) {
		if (file.eof())
			return v; // if the file has no newline at the end
		std::getline(file, s);
		if (s == "")
			return v; // if the file has a newline, then eof, or 2 newlines in a row after a word
		v.emplace_back(s);
	}
}

std::vector<adjectif_possessif> load_adjectifs_possessifs(const std::string& path) {
	std::ifstream file{ path };
	std::string s;

	std::vector<adjectif_possessif> v{};
	while (true) {
		if (file.eof())
			return v; // if the file has no newline at the end
		std::getline(file, s);
		if (s == "")
			return v; // if the file has a newline, then eof, or 2 newlines in a row after a word
		v.emplace_back(s);
	}
}

std::vector<english_possessive_adjective> load_english_possessive_adjectives(const std::string& path) {
	std::ifstream file{ path };
	std::string s;

	std::vector<english_possessive_adjective> v{};
	while (true) {
		if (file.eof())
			return v; // if the file has no newline at the end
		std::getline(file, s);
		if (s == "")
			return v; // if the file has a newline, then eof, or 2 newlines in a row after a word
		v.emplace_back(s);
	}
}
