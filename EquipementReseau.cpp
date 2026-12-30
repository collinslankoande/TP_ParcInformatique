#include "EquipementReseau.h"
#include <iostream>
#include <stdexcept>

EquipementReseau::EquipementReseau(const std::string& sn, const std::string& marque,
                                   const std::string& modele, int annee, double prix,
                                   int nbPorts, double debitGbps, const std::string& adresseIP)
    : Equipement(sn, marque, modele, annee, prix),
      nbPorts(nbPorts), debitGbps(debitGbps), adresseIP(adresseIP) {
    if (nbPorts <= 0 || debitGbps <= 0)
        throw std::invalid_argument("Caracteristiques reseau invalides");
}

// 7% du prix, + 5 par port si debit >= 10 Gbps
double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    double cout = getPrixAchat() * 0.07;
    if (debitGbps >= 10) cout += nbPorts * 5;
    return cout;
}

std::string EquipementReseau::getCategorie() const { return "Equipement reseau"; }

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: Ports=" << nbPorts << " | Debit=" << debitGbps
              << " Gbps | IP Admin=" << adresseIP << "\n";
}
