#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <algorithm>
#include <sstream>
#include <cmath>
#include <locale>


bool MainWindow::isOperator(const std::string& s) {
    return s == "x" || s == "/" || s == "-" || s == "+";
}

void MainWindow::calculateResult() {
    if (valeurs.empty()) return;

    // Étape 1 : Préparation de l'expression pour l'évaluation
    std::string expression = "";
    for (const std::string& item : valeurs) {
        expression += item;
    }

    // les opérateurs sont formatés pour l'analyse
    std::replace(expression.begin(), expression.end(), 'x', '*');

    // Évaluation séquentielle
    double result = 0.0;
    std::string currentNumber = "";
    char currentOperator = '+'; // Commence toujours par l'addition (resultat + premier_nombre)

    // Ajout d'un caractère de fin pour garantir que le dernier nombre est traité
    expression += 'E';

    for (char c : expression) {
        // Inclure le point '.' dans les caractères valides pour un nombre
        if (std::isdigit(c) || c == '.') {
            currentNumber += c;
        } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == 'E') {
            if (!currentNumber.empty()) {

                // std::stod(currentNumber) est une fonction pour convertir la chaîne avec un point en double.
                try {
                    double number = std::stod(currentNumber);

                    if (currentOperator == '+') {
                        result += number;
                    } else if (currentOperator == '-') {
                        result -= number;
                    } else if (currentOperator == '*') {
                        result *= number;
                    } else if (currentOperator == '/') {
                        if (number != 0) {
                            result /= number;
                        } else {
                            ui->label_2->setText("ERREUR: Division par 0");
                            valeurs.clear();
                            valeurs.push_back("0");
                            return;
                        }
                    }
                } catch (const std::exception& e) {
                    // Gérer les erreurs de conversion
                    ui->label_2->setText("ERREUR: Format Numérique");
                    valeurs.clear();
                    valeurs.push_back("0");
                    return;
                }
            }
            // Préparer pour l'opération suivante
            currentNumber = "";
            currentOperator = c;
        }
    }

    // Étape 3 : Afficher le résultat et réinitialiser l'état
    std::ostringstream oss;
    oss << result;

    valeurs.clear();
    valeurs.push_back(oss.str());
    valeurs.push_back("=");

    ui->lcdNumber->display(result);
}

// Affichage de l'opération dans le label
void MainWindow::updateDisplay() {
    std::string expression = "";
    for (const std::string& item : valeurs) {
        expression += item;
    }
    ui->label_2->setText(QString::fromStdString(expression));
}


// Ajouter des nombres ou opérations
void MainWindow::addNumOrOperation(std::string oper, bool isNum) {

    // Supprimer l'égal précédent si présent
    if (!valeurs.empty() && valeurs.back() == "=") {
        valeurs.pop_back(); // Supprime le symbole '='

        // Si c'est un nouveau nombre alors supprimer aussi le résultat précédent
        if (isNum && oper != ".") {
            valeurs.clear();
        }
    }

    // Logique si le vecteur est vide
    if (valeurs.empty()) {
        if (isNum) {
            if (oper == ".") {
                valeurs.push_back("0.");
            } else if (oper != "=") {
                valeurs.push_back(oper);
            }
        }
    } else {
        // Utilisation d'une référence pour la modification
        std::string& lastValue = valeurs.back();

        if (oper == "=") {
            // Si "=" est cliqué, calculer et sortir
            if (!isOperator(lastValue)) { // Évite de calculer si le dernier élément est un opérateur
                calculateResult();
            }
            return;
        }

        // Gestion des nombres (isNum = true)
        if (isNum) {

            if (isOperator(lastValue)) {
                // Si la dernière valeur est un opérateur, on commence un nouveau nombre
                valeurs.push_back(oper);
            } else {
                // Si c'est un nombre, on concatène, mais on vérifie le point décimal

                // Vérifier si un point est déjà dans le nombre
                if (oper == ".") {
                    std::string::iterator havePoint = std::find(lastValue.begin(), lastValue.end(), '.');
                    if (havePoint == lastValue.end()) {
                        lastValue += oper; // Ajout du point si non trouvé
                    }
                    // Si le point est déjà là, on ne fait rien
                } else {
                    // C'est un chiffre (0-9), on l'ajoute
                    lastValue += oper;
                }
            }

        // Gestion des opérateurs (isNum = false)
        } else {

            bool isLastOperator = isOperator(lastValue); // Utilise la fonction utilitaire

            if (isLastOperator) {
                lastValue = oper; // Remplacer l'opérateur précédent
            } else {
                // Si le nombre se termine par un point, le retirer avant d'ajouter l'opérateur
                if (!lastValue.empty() && lastValue.back() == '.') {
                    lastValue.pop_back();
                }
                valeurs.push_back(oper); // Ajouter le nouvel opérateur
            }
        }
    }

    updateDisplay();
}

void MainWindow::setClickableButton() {
    connect(ui->pushButton, &QPushButton::clicked, this, [this](){
        addNumOrOperation("7", true);
    });

    connect(ui->pushButton_2, &QPushButton::clicked, this, [this](){
        addNumOrOperation("8", true);
    });

    connect(ui->pushButton_3, &QPushButton::clicked, this, [this](){
        addNumOrOperation("9", true);
    });

    connect(ui->pushButton_4, &QPushButton::clicked, this, [this](){
        addNumOrOperation("+", false);
    });

    connect(ui->pushButton_5, &QPushButton::clicked, this, [this](){
        addNumOrOperation("4", true);
    });

    connect(ui->pushButton_6, &QPushButton::clicked, this, [this](){
        addNumOrOperation("5", true);
    });

    connect(ui->pushButton_7, &QPushButton::clicked, this, [this](){
        addNumOrOperation("6", true);
    });

    connect(ui->pushButton_8, &QPushButton::clicked, this, [this](){
        addNumOrOperation("-", false);
    });

    connect(ui->pushButton_9, &QPushButton::clicked, this, [this](){
        addNumOrOperation("1", true);
    });

    connect(ui->pushButton_10, &QPushButton::clicked, this, [this](){
        addNumOrOperation("2", true);
    });

    connect(ui->pushButton_11, &QPushButton::clicked, this, [this](){
        addNumOrOperation("3", true);
    });

    connect(ui->pushButton_12, &QPushButton::clicked, this, [this](){
        addNumOrOperation("x", false);
    });

    connect(ui->pushButton_13, &QPushButton::clicked, this, [this](){
        addNumOrOperation("0", true);
    });

    connect(ui->pushButton_14, &QPushButton::clicked, this, [this](){
        addNumOrOperation(".", true);
    });

    connect(ui->pushButton_15, &QPushButton::clicked, this, [this](){
        addNumOrOperation("=", false);
    });

    connect(ui->pushButton_16, &QPushButton::clicked, this, [this](){
        addNumOrOperation("/", false);
    });
}


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Initialisation pour que le "." soit le séparateur décimal
    std::locale::global(std::locale::classic());

    // Initialiser le LCD à 0
    ui->lcdNumber->display(0);

    // Initialiser les boutons
    setClickableButton();
}

MainWindow::~MainWindow()
{
    delete ui;
}
