# TP4 : Gestion d'un parc informatique (CI1)

Nom : ..................   Groupe : ..................

## Partie 1 : Analyse et modélisation

**1.1.a En C**, on ferait une `struct Equipement` avec un champ `type` et une `union` pour les données propres à chaque catégorie. Problème : rien n'empêche de lire le mauvais membre de l'union (par exemple les ports d'un serveur). Le code se remplit de `switch` et devient difficile à lire.

**1.1.b** Le coût serait calculé par une seule fonction avec un `switch(type)`. Pour ajouter un Onduleur, il faut modifier cette fonction (et tous les autres `switch`), avec le risque de casser ce qui marchait.

**1.1.c** En C, n'importe qui peut écrire `e.etat = EN_SERVICE;`. En C++, `etat` est privé : on passe obligatoirement par `changerEtat()`, qui refuse de réactiver un équipement hors service.

**1.2. Les classes**

| Classe | Rôle | Attributs | Méthodes principales |
|---|---|---|---|
| Equipement (abstraite) | Partie commune | id, numeroSerie, marque, modele, annee, prix, etat | changerEtat, afficherInfos, calculerCoutMaintenance, getCategorie |
| PosteTravail | Ordinateur d'un employé | os, ramGo, utilisateur | affecterUtilisateur |
| Serveur | Machine d'hébergement | nbCoeurs, stockageTo, estVirtualise | maintenance et affichage redéfinis |
| EquipementReseau | Switch, routeur, borne | nbPorts, debitGbps, adresseIP | maintenance et affichage redéfinis |
| ParcInformatique | Gère la liste | vector d'équipements | ajouter, rechercher, supprimer, afficher, totaux |

**1.3. Schéma**

    ParcInformatique  <>------ 0..*  Equipement (abstraite)
      (composition)                       ^
                                          |  héritage
                      +-------------------+-------------------+
                      |                   |                   |
                 PosteTravail          Serveur        EquipementReseau

## Partie 2 : Encapsulation

**2.2** Tous les getters sont `const` car ils lisent l'objet sans le modifier. On peut donc les appeler sur un objet constant.
Le changement d'état interdit lève une exception `std::logic_error`. Le numéro de série est vérifié à la construction et n'a pas de setter, pour éviter de créer un doublon dans le parc.

**2.3** Il n'y a pas de `setId` car l'id doit rester unique et ne jamais changer. C'est un **invariant** : une règle toujours vraie pendant la vie de l'objet.

Remarque : à partir de la Partie 5, `Equipement` est abstraite. Les tests des Parties 2 et 3 sont donc faits avec les classes filles.

## Partie 3 : Constructeurs et destructeur

**3.4** La liste d'initialisation donne la valeur au moment où l'attribut est créé. Dans le corps `{ }`, l'attribut existe déjà et on lui donne une nouvelle valeur. La liste est obligatoire, par exemple :
1. pour un attribut `const` ou une référence ;
2. pour une classe mère (ou un attribut objet) sans constructeur par défaut.

## Partie 4 : Héritage

**4.4** `protected` rend un membre accessible à la classe et à ses filles, mais pas à l'extérieur. On garde les attributs en `private` pour que même les filles ne puissent pas les modifier sans contrôle. Elles utilisent les getters.

## Partie 5 : Polymorphisme

**5.2** Sans destructeur virtuel, `delete` sur un `Equipement*` qui pointe vers un `Serveur` est un **comportement indéfini**. En pratique, le destructeur de `Serveur` risque de ne pas être appelé et des ressources peuvent fuir.

**5.4** Pour ajouter des imprimantes, on ne modifie **rien** dans `ParcInformatique`. On crée une classe `Imprimante` qui hérite de `Equipement` et redéfinit les méthodes virtuelles. C'est le principe Ouvert/Fermé : ouvert à l'extension, fermé à la modification.

## Partie 6 : Complexité et synthèse

**6.2.a** Pire cas avec un `std::vector` :

| Opération | Complexité | Raison |
|---|---|---|
| ajouterEquipement | O(n) | on vérifie les doublons |
| rechercherParId | O(n) | on parcourt la liste |
| supprimerEquipement | O(n) | recherche puis décalage |
| calculerCoutTotalMaintenance | O(n) | on visite chaque élément |

(On considère que comparer deux numéros de série coûte O(1).)

**6.2.b** Avec 500 000 équipements : `std::unordered_map<int, std::unique_ptr<Equipement>>`. La recherche par id devient O(1) en moyenne (O(n) dans le pire cas). `std::map` donnerait O(log n).

**6.2.c** Un appel virtuel coûte O(1) : c'est un petit coût fixe pour trouver la bonne méthode. Le parcours du parc coûte O(n) : il grandit avec le nombre d'équipements.

**6.3 Synthèse**

Sécurité des données :
En C, les champs d'une struct sont accessibles à tous.
En C++, ils sont privés et les règles sont vérifiées par la classe.

Lisibilité :
En C, les `switch` sur le type sont répétés à plusieurs endroits.
En C++, chaque classe regroupe ses données et ses traitements.

Gestion de la mémoire :
En C, on appelle `malloc` et `free` à la main, avec un risque d'oubli.
En C++, `unique_ptr` libère automatiquement la mémoire.

Évolution :
En C, un nouveau type oblige à modifier le code existant.
En C++, on ajoute une nouvelle classe fille.

Conclusion : la programmation orientée objet demande plus de préparation au début,
mais le programme est ensuite plus sûr et plus facile à faire évoluer.
