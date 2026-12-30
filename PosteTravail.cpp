#include "PosteTravail.h"
#include <iostream>
#include <stdexcept>

PosteTravail::PosteTravail(const std::string& sn, const std::string& marque,
                           const std::string& modele, int annee, double prix,
                           const std::string& os, int ramGo, const std::string& utilisateur)
    : Equipement(sn, marque, modele, annee, prix),
      os(os), ramGo(ramGo), utilisateur(utilisateur) {
    if (ramGo <= 0) throw std::invalid_argument("RAM invalide");
}

void PosteTravail::affecterUtilisateur(const std::string& nom) { utilisateur = nom; }

// 5% du prix, + 25 si RAM > 32 Go
double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    double cout = getPrixAchat() * 0.05;
    if (ramGo > 32) cout += 25;
    return cout;
}

std::string PosteTravail::getCategorie() const { return "Poste de travail"; }

void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();    // partie commune
    std::cout << "Details: OS=" << os << " | RAM=" << ramGo
              << " Go | Utilisateur=" << utilisateur << "\n";
}
