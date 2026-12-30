#ifndef POSTETRAVAIL_H
#define POSTETRAVAIL_H
#include "Equipement.h"

class PosteTravail : public Equipement {
private:
    std::string os;
    int ramGo;
    std::string utilisateur;

public:
    PosteTravail(const std::string& sn, const std::string& marque, const std::string& modele,
                 int annee, double prix, const std::string& os, int ramGo,
                 const std::string& utilisateur = "Non affecte");
    void affecterUtilisateur(const std::string& nom);
    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
    void afficherInfos() const override;
};

#endif
