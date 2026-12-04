#ifndef SEARCHING_H
#define SEARCHING_H

#include <string>
#include <vector>
#include "models.h"

std::vector<Paket> cariBerdasarkanNama(const std::vector<Paket>& data,
const std::string& keyword);

std::vector<Paket> cariBerdasarkanRentangBiaya(const std::vector<Paket>& data,
int biayaMin, int biayaMax);

void tampilkanHasilPencarian(const std::vector<Paket>& hasil);

void menuPencarian(const std::vector<Paket>& data);

#endif