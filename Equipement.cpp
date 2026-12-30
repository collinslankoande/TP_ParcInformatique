#include "Equipement.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;

std::string etatToString(EtatEquipement etat) {
    if (etat == EtatEquipement::EN_SERVICE) return "En service";
    if (etat == EtatEquipement::EN_MAINTENANCE) return "En maintenance";
    return "Hors service";
}

Equipement::Equipement(const std::string& numeroSerie, const std::string& marque,
                       const std::string& modele, int annee, double prix)
    : id(0), numeroSerie(numeroSerie), marque(marque), modele(modele),
      anneeAcquisition(annee), prixAchat(prix), etat(EtatEquipement::EN_SERVICE) {
    if (numeroSerie.empty()) throw std::invalid_argument("Numero de serie vide");
    if (prix <= 0) throw std::invalid_argument("Prix d'achat invalide");
    if (annee < 1990) throw std::invalid_argument("Annee invalide");
    id = prochainId++;          // id donne seulement si les donnees sont valides
    nbEquipementsActifs++;
}

Equipement::Equipement(const Equipement& autre)
    : id(prochainId++), numeroSerie(autre.numeroSerie), marque(autre.marque),
      modele(autre.modele), anneeAcquisition(autre.anneeAcquisition),
      prixAchat(autre.prixAchat), etat(autre.etat) {
    nbEquipementsActifs++;
}

Equipement::~Equipement() {
    nbEquipementsActifs--;
}

int Equipement::getId() const { return id; }
const std::string& Equipement::getNumeroSerie() const { return numeroSerie; }
double Equipement::getPrixAchat() const { return prixAchat; }
EtatEquipement Equipement::getEtat() const { return etat; }
int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs; }

void Equipement::setPrixAchat(double prix) {
    if (prix <= 0) throw std::invalid_argument("Prix d'achat invalide");
    prixAchat = prix;
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    // Regle metier : un equipement hors service est reforme pour toujours
    if (etat == EtatEquipement::HORS_SERVICE)
        throw std::logic_error("Equipement hors service : changement d'etat refuse");
    etat = nouvelEtat;
}

void Equipement::afficherInfos() const {
    std::cout << std::fixed << std::setprecision(2)
              << "[ID #" << id << "] " << getCategorie() << " | SN: " << numeroSerie
              << " | " << marque << " " << modele << " (" << anneeAcquisition << ")\n"
              << "Etat: " << etatToString(etat) << " | Prix achat: " << prixAchat
              << " DH | Maintenance/an: " << calculerCoutMaintenance() << " DH\n";
}
