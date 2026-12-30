#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H
#include <string>

// Les 3 etats possibles d'un equipement
enum class EtatEquipement { EN_SERVICE, EN_MAINTENANCE, HORS_SERVICE };

std::string etatToString(EtatEquipement etat);

// Classe mere abstraite : on ne peut pas creer un "Equipement" tout seul
class Equipement {
private:
    int id;
    std::string numeroSerie;
    std::string marque;
    std::string modele;
    int anneeAcquisition;
    double prixAchat;
    EtatEquipement etat;

    static int prochainId;            // partage par tous les objets
    static int nbEquipementsActifs;

public:
    Equipement(const std::string& numeroSerie, const std::string& marque,
               const std::string& modele, int annee, double prix);
    Equipement(const Equipement& autre);                    // constructeur de copie
    Equipement& operator=(const Equipement&) = delete;      // l'id ne change jamais
    virtual ~Equipement();

    // Getters (const : ils ne modifient rien)
    int getId() const;
    const std::string& getNumeroSerie() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;
    static int getNbEquipementsActifs();

    // Setters avec controle
    void setPrixAchat(double prix);
    void changerEtat(EtatEquipement nouvelEtat);

    // Methodes virtuelles
    virtual double calculerCoutMaintenance() const = 0;     // virtuelle pure
    virtual std::string getCategorie() const = 0;           // virtuelle pure
    virtual void afficherInfos() const;
};

#endif
