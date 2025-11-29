#pragma once
#include <string>
#include <utility>
#include <variant>

enum personne {
	je,
	tu,
	il_elle,
	nous,
	vous,
	ils_elles,
	personne_max
};

enum temps {
	présent,
	temps_max
};

struct verbe_français {
	std::string infinitif;
	std::string conjugaisons[personne_max * temps_max];
	std::strong_ordering operator<=>(const verbe_français&) const = default;
};

struct verbe_français_infinitif {
	std::string infinitif;
	std::strong_ordering operator<=>(const verbe_français_infinitif&) const = default;
};

struct instance_de_verbe_conjugué_français {
	std::reference_wrapper<const verbe_français> verbe;
	int personne;
	int temps;
	inline std::strong_ordering operator<=>(const instance_de_verbe_conjugué_français& other) const {
		if (auto cmp = verbe.get() <=> other.verbe.get(); cmp != std::strong_ordering::equivalent)
			return cmp;
		if (auto cmp = personne <=> other.personne; cmp != std::strong_ordering::equivalent)
			return cmp;
		if (auto cmp = temps <=> other.temps; cmp != std::strong_ordering::equivalent)
			return cmp;
		return std::strong_ordering::equivalent;
	}
};

struct nom_propre {
	std::string mot;
	std::strong_ordering operator<=>(const nom_propre&) const = default;
};

struct nom_commun_français {
	std::string mot;
	std::strong_ordering operator<=>(const nom_commun_français&) const = default;
};

struct adjectif_possessif {
	std::string mot;
	std::strong_ordering operator<=>(const adjectif_possessif&) const = default;
};

enum class type_de_mot_français {
	nom_commun,
	verbe_infinitif,
	instance_de_verbe_conjugué,
	adjectif_possessif
};

struct mot_français {
	std::variant<
		nom_commun_français,
		verbe_français_infinitif,
		instance_de_verbe_conjugué_français,
		adjectif_possessif
	> value;
	std::strong_ordering operator<=>(const mot_français& other) const {
		if (auto cmp = value.index() <=> other.value.index(); cmp != std::strong_ordering::equivalent)
			return cmp;

		return std::visit(
			[&](const auto& a, const auto& b) -> std::strong_ordering {
				if constexpr (std::is_same_v<std::remove_cvref_t<decltype(a)>, std::remove_cvref_t<decltype(b)>>) {
					return a <=> b;
				}
				else {
					throw;
				}
			}, value, other.value);
	}
};

enum person {
	i,
	you,
	he_she_it,
	we,
	you_plural,
	they,
	person_max
};

enum tense {
	present,
	tense_max
};

struct english_verb {
	std::string infinitive;
	std::string conjugations[person_max * tense_max];
	std::strong_ordering operator<=>(const english_verb&) const = default;
};

struct english_infinitive_verb {
	std::string infinitif;
	std::strong_ordering operator<=>(const english_infinitive_verb&) const = default;
};

struct instance_of_english_conjugated_verb {
	std::reference_wrapper<const english_verb> verb;
	int person;
	int tense;
	std::strong_ordering operator<=>(const instance_of_english_conjugated_verb&) const = default;
};

struct proper_name {
	std::string word;
	std::strong_ordering operator<=>(const proper_name&) const = default;
};

struct english_noun {
	std::string word;
	std::strong_ordering operator<=>(const english_noun&) const = default;
};

struct english_possessive_adjective {
	std::string word;
	std::strong_ordering operator<=>(const english_possessive_adjective&) const = default;
};

struct english_word {
	std::variant<
		english_noun,
		english_infinitive_verb,
		instance_of_english_conjugated_verb,
		english_possessive_adjective
	> value;
	std::strong_ordering operator<=>(const english_word&) const = default;
};
