#include "uincampus/note.hpp"
#include <expected>
#include <format>
#include <stdexcept>
#include <string>

namespace uin {

namespace {

std::string messageNoteInvalide(double valeur) {
  return std::format("Note invalide : {} (attendu entre {} et {})", valeur,
                     noteMin, noteMax);
}

} // namespace

Note::Note(double valeur) : valeur_{valeur} {
  if (!estNoteValide(valeur_)) {
    throw std::invalid_argument(messageNoteInvalide(valeur_));
  }
}

std::expected<Note, std::string> Note::essayer(double valeur) {
  if (!estNoteValide(valeur)) {
    return std::unexpected(messageNoteInvalide(valeur));
  }
  return Note{valeur};
}

Note Note::depuisBareme(double valeur, double bareme) {
  if (!(bareme > 0.0)) {
    throw std::invalid_argument(std::format("Barème invalide : {}", bareme));
  }
  return Note{valeur * noteMax / bareme}; // le constructeur vérifie le résultat
}

} // namespace uin
