#include <iostream>
#include <memory>
#include <stdexcept>
#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

void afficherCompteur(const std::string& moment) {
    std::cout << moment << " : " << Equipement::getNbEquipementsActifs() << " equipement(s)\n";
}

void afficherFinances(const ParcInformatique& parc) {
    std::cout << "Cout total d'acquisition : " << parc.calculerCoutTotalAcquisition() << " DH\n"
              << "Cout annuel de maintenance : " << parc.calculerCoutTotalMaintenance() << " DH\n";
    afficherCompteur("Equipements en memoire");
}

int main() {
    std::cout << "=== TEST 1 : cycle de vie des objets ===\n";
    afficherCompteur("Avant le bloc");
    {
        PosteTravail p("TEST-1", "HP", "ProBook", 2025, 8000, "Windows 11", 16);
        PosteTravail copie(p);                      // copie : nouvel id
        auto s = std::make_unique<Serveur>("TEST-2", "Dell", "R650", 2025, 40000, 8, 2, false);
        std::cout << "id original=" << p.getId() << ", id copie=" << copie.getId() << "\n";
        std::cout << "Maintenance serveur 8 coeurs : " << s->calculerCoutMaintenance() << " DH\n";
        afficherCompteur("Dans le bloc");
    }
    afficherCompteur("Apres le bloc");

    std::cout << "\n=== TEST 2 : donnees invalides ===\n";
    try {
        PosteTravail faux("TEST-3", "HP", "X", 2025, -5, "Linux", 8);
    } catch (const std::invalid_argument& ex) {
        std::cout << "Refuse : " << ex.what() << "\n";
    }

    ParcInformatique parc;
    parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "DELL-001", "Dell", "Latitude 5540", 2024, 14000, "Ubuntu 24.04", 64));
    parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "LEN-002", "Lenovo", "ThinkPad T14", 2023, 11000, "Windows 11", 16));
    parc.ajouterEquipement(std::make_unique<Serveur>(
        "HPE-104", "HPE", "DL380", 2023, 65000, 32, 8, true));
    parc.ajouterEquipement(std::make_unique<Serveur>(
        "DELL-SRV-2", "Dell", "R750", 2022, 50000, 16, 4, false));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "CSCO-09", "Cisco", "Catalyst 9200", 2022, 22000, 48, 10, "192.168.10.1"));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "TPL-010", "TP-Link", "SG1024", 2021, 3000, 24, 1, "192.168.10.2"));

    std::cout << "\n=== TEST 3 : numero de serie en double ===\n";
    bool ok = parc.ajouterEquipement(std::make_unique<Serveur>(
        "HPE-104", "HPE", "DL360", 2024, 30000, 8, 1, false));
    std::cout << (ok ? "Ajoute" : "Rejete : numero de serie deja existant") << "\n";

    std::cout << "\n=== TEST 4 : affectation et changements d'etat ===\n";
    Equipement* e = parc.rechercherParNumeroSerie("DELL-001");
    if (e != nullptr) {
        e = parc.rechercherParId(e->getId());       // recherche par identifiant
        auto poste = dynamic_cast<PosteTravail*>(e);
        if (poste != nullptr) poste->affecterUtilisateur("M. Ben Abdellah");
    }

    Equipement* serveur = parc.rechercherParNumeroSerie("HPE-104");
    if (serveur != nullptr) serveur->changerEtat(EtatEquipement::EN_MAINTENANCE);

    Equipement* reseau = parc.rechercherParNumeroSerie("CSCO-09");
    if (reseau != nullptr) {
        reseau->changerEtat(EtatEquipement::HORS_SERVICE);
        std::cout << "Maintenance apres reforme : " << reseau->calculerCoutMaintenance() << " DH\n";
        try {
            reseau->changerEtat(EtatEquipement::EN_SERVICE);
        } catch (const std::logic_error& ex) {
            std::cout << "Refuse : " << ex.what() << "\n";
        }
    }

    std::cout << "\n=== INVENTAIRE COMPLET ===\n";
    parc.afficherInventaire();

    std::cout << "\n=== EQUIPEMENTS EN SERVICE ===\n";
    parc.afficherParEtat(EtatEquipement::EN_SERVICE);

    std::cout << "\n=== RECAPITULATIF ===\n";
    afficherFinances(parc);

    std::cout << "\n=== TEST 5 : suppression ===\n";
    if (serveur != nullptr) {
        int id = serveur->getId();
        std::cout << (parc.supprimerEquipement(id) ? "Supprime" : "Introuvable") << "\n";
        serveur = nullptr;                          // l'objet n'existe plus
        std::cout << (parc.supprimerEquipement(id) ? "Supprime" : "Introuvable") << "\n";
    }
    afficherFinances(parc);
    return 0;
}
