#pragma once

#include <string>

/**
 * @brief Zapis i odczyt checkpointu (numer ostatnio odblokowanego sektora) z prostego pliku tekstowego.
 *
 * Plik zawiera jedną liczbę. Brak pliku lub błędna zawartość oznacza "brak zapisu" (0),
 * wtedy pozycja CONTINUE w menu jest wyszarzona.
 */
namespace checkpoint {

/** @return numer sektora z pliku albo 0, jeśli zapisu nie ma */
int load(const std::string& path);

/** @brief Zapisuje numer sektora; tworzy katalog, jeśli nie istnieje. Błędy zapisu są ignorowane. */
void save(const std::string& path, int sector);

}  // namespace checkpoint
