#include "Serveur.h"
#include <iostream>
#include <stdexcept>

Serveur::Serveur(const std::string& sn, const std::string& marque, const std::string& modele,
                 int annee, double prix, int nbCoeurs, double stockageTo, bool estVirtualise)
    : Equipement(sn, marque, modele, annee, prix),
      nbCoeurs(nbCoeurs), stockageTo(stockageTo), estVirtualise(estVirtualise) {
    if (nbCoeurs <= 0 || stockageTo <= 0)
        throw std::invalid_argument("Caracteristiques du serveur invalides");
}

// 10% du prix, + 15 par coeur au-dela de 16
double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    double cout = getPrixAchat() * 0.10;
    if (nbCoeurs > 16) cout += (nbCoeurs - 16) * 15;
    return cout;
}

std::string Serveur::getCategorie() const { return "Serveur"; }

void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: CPU=" << nbCoeurs << " coeurs | Stockage=" << stockageTo
              << " To | Virtualise=" << (estVirtualise ? "Oui" : "Non") << "\n";
}
