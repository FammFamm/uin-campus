#include "uincampus/calculs.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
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

double moyenne(std::span<const double> notes,
               std::span<const double> coefficients) {
  assert(!notes.empty() && "moyenne() : aucune note");
  assert(notes.size() == coefficients.size() &&
         "moyenne() : tailles incompatibles");

  double sommePonderee{0.0};
  double sommeCoefs{0.0};
  for (std::size_t i{0}; i < notes.size(); ++i) {
    sommePonderee += notes[i] * coefficients[i];
    sommeCoefs += coefficients[i];
  }
  assert(sommeCoefs > 0.0 && "moyenne() : somme des coefficients nulle");
  return sommePonderee / sommeCoefs;
}

Statistiques calculerStatistiques(std::span<const double> notes) {
  assert(!notes.empty() && "calculerStatistiques() : aucune note");

  const auto [minIt, maxIt] = std::minmax_element(notes.begin(), notes.end());
  const double moy = moyenne(notes);

  double sommeCarres{0.0};
  for (double note : notes) {
    const double ecart = note - moy;
    sommeCarres += ecart * ecart;
  }

  return Statistiques{
      .minimum = *minIt,
      .maximum = *maxIt,
      .moyenne = moy,
      .ecartType = std::sqrt(sommeCarres / static_cast<double>(notes.size())),
  };
}

int compterValidees(std::span<const double> notes, double seuil) {
  const auto nb = std::count_if(notes.begin(), notes.end(),
                                [seuil](double note) { return note >= seuil; });
  return static_cast<int>(nb);
}

double arrondir(double valeur, int decimales) {
  const double facteur = std::pow(10.0, decimales);
  return std::round(valeur * facteur) / facteur;
}

} // namespace uin