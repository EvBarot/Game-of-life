#pragma once
#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include "Grid.hpp"
#include <filesystem>
#include <stdexcept>


class FileManager {
    private:
    std::filesystem::path inPath;
    std::filesystem::path outFolder;

    int col=0, line=0;
    std::vector<std::vector<bool>>grid;

    public:

    FileManager(const std::string file) : inPath(file) {
        /*Etablissment de la direction des fichiers de sorties (soit <nom_du_fichier_entrée> + _out)*/
        outFolder = inPath.parent_path() / (inPath.stem().string() + "_out");
        
        std::ifstream fichier(inPath);

        if (!fichier) {
            throw std::runtime_error("[Error] Impossible d'ouvrir le fichier");
        }

        /*Récupération du nombre de ligne et colonne de la grille dans la première ligne du fichier*/
        if (!(fichier >> line >> col) ||  line <= 0 || col <= 0) {
             throw std::runtime_error("[Error] Dimensions invalides sur la premiere ligne");
        }
        

        /*Etablissement des mesures de la grille de réception*/
        grid.assign(line, std::vector<bool>(col));


        for (int l=0; l < line; l++) {
            for (int c=0; c < col; c++) {

                int cell = -1;
                if (!(fichier >> cell)) {
                    throw std::runtime_error("[Error] Cellule manquante");

                } if (cell != 0 && cell != 1) {
                    throw std::runtime_error("[Error] Les cellules doivent etre de 1 ou 0");
                }

                /*Si cellule == 1 alors TRUE sinon FALSE dans notre grille bool*/
                grid[l][c] = (cell == 1);
    
            }
        }
        
    }



    /*Fonction d'écriture des fichiers de sortie*/
    void write(const Grid& grid, int iteration) const {

        /*sans effet si le dossier existe déjà*/ 
        std::filesystem::create_directories(outFolder);   

        /*Etablissement du nom des fichiers de sortie :
        Nom_fichier + Iterations 
        (avec 0 pour l'initial)*/
        const std::filesystem::path outFichier =
            outFolder / (inPath.stem().string() + "_" + std::to_string(iteration)
                      + inPath.extension().string());

        std::ofstream fichier(outFichier);
        if (!fichier)
            throw std::runtime_error("[Error] Impossible d'ecrire le fichier : " + outFichier.string());



        /*Ecriture sous le même format du fichier d'entrée :
        - première ligne : nb_ligne nb_colonne
        - grille (avec espace entre les cellules " " et saut de ligne "\n")*/
        fichier << grid.getLine() << " " << grid.getCol() << "\n";
        for (int l = 0; l < grid.getLine(); l++) {
            for (int c = 0; c < grid.getCol(); c++) {
                if (c > 0) fichier << " ";
                    if (grid.at(l, c).isAlive()) {fichier << 1;} else {fichier << 0;}
            }
            fichier << "\n";
        }

        if (!fichier)
            throw std::runtime_error("[Error] pendant l'ecriture de : " + outFichier.string());
    }


    int getFiCol() {return col;}
    int getFiLine() {return line;}
    std::vector<std::vector<bool>>getFiGrid() {return grid;}
};