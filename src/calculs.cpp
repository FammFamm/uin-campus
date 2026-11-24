#include "uincampus/calculs.hpp"

#include <cassert>
#include <numeric>
#include <span>

namespace uin {

double somme(std::span<const double> valeurs) {
  return std::accumulate(valeurs.begin(), valeurs.end(), 0.0);
}

double moyenne(std::span<const double> notes) {
  assert(!notes.empty() && "moyenne() : aucune note");
  return somme(notes) / static_cast<double>(notes.size());
}

// Pour moyenne pondérée, calculerStatistiques et compterValidees :
// remplace const std::vector<double>& par std::span<const double>
// et garde le même corps de fonction qu'au chapitre 4.

} // namespace uin