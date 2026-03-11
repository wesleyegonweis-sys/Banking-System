#include <iostream>
#include <string>
#include <random>
#include <fstream>
#include <ranges>
#include <vector>

double Zielstand = 0.00;

class Konto_Erstellen {
public:
    std::string Kontoname     = "";
    std::string passcode      = "";
    long long int Kontonummer = 0;
    double KontoStand         = 0.0;

    int starthashing(std::string passwort) {
        int start = 0;
        for (char hashingvalue : passwort) {
            start += int(hashingvalue) * 31;
        }
        return start;
    }






    Konto_Erstellen() {
        std::random_device random;
        std::default_random_engine generator(random());
        std::uniform_int_distribution<long long int> distribution(100000000LL, 120000000000LL);
        Kontonummer = distribution(generator);
    }

    void Registrieren() {
        std::cout << "Kontonamen: ";
        std::cin >> Kontoname;

        std::cout << "Passcode: ";
        std::cin >> passcode;

        std::ofstream Datei("KontoDaten.txt", std::ios::app);

        if (!Datei) {
            std::cerr << "Datei konnte nicht geöffnet werden.\n";
            return;
        }

        Datei << "Der Konto name lautet : "      << Kontoname   << "\n";
        Datei << "Das Konto passcode lautet : "  << starthashing(passcode)    << "\n";
        Datei << "Die Kontonummer lautet : "      << Kontonummer << "\n";
        Datei << "Ihr Kontostand lautet :" << KontoStand << "\n";
        Datei << "------------------------\n";
        Datei.close(); // einmal reicht

        std::cout << "Konto erstellt! Ihre Kontonummer: " << Kontonummer << "\n";
    }

    void Login() {
        std::ifstream Datei("KontoDaten.txt");

        if (!Datei) {
            std::cerr << "Datei konnte nicht geöffnet werden.\n";
            return;
        }

        std::string Typed_Name     = "";
        std::string Typed_Passcode = "";

        std::cout << "Kontoname: ";
        std::cin >> Typed_Name;
        std::cout << "Passcode: ";
        std::cin >> Typed_Passcode;

        std::string zeile          = "";
        std::string Datei_Name     = "";
        std::string Datei_Passcode = "";
        int zeilennummer           = 0;

        while (std::getline(Datei, zeile)) {
            zeilennummer++;
            std::cout << zeilennummer << ": " << zeile << "\n";

            if (zeile.rfind("Der Konto name lautet : ", 0) == 0)
                Datei_Name = zeile.substr(24);
            else if (zeile.rfind("Das Konto passcode lautet : ", 0) == 0)
                Datei_Passcode = zeile.substr(29);

            // INNERHALB der Schleife — jeden Eintrag prüfen
            if (!Datei_Name.empty() && !Datei_Passcode.empty()) {
                if (Typed_Name == Datei_Name && std::to_string(starthashing(Typed_Passcode)) == Datei_Passcode) {
                    std::cout << "Login erfolgreich!\n";
                    Datei.close();
                    return;
                }
                Datei_Name     = "";
                Datei_Passcode = "";
            }
        }

        Datei.close();
        std::cout << "Falscher Name oder Passcode.\n";
    }

    void Einzahlen() {
        std::ifstream Datei("KontoDaten.txt");
        std::vector<std::string> alleZeilen; // ← NEU

        if (!Datei) {
            std::cerr << "KontoDaten konnten nicht geladen werden" << std::endl;
            return;
        }
        std::string Transaktion = "";
        std::string Typed_Kontonummer = "";
        std::string Typed_Kontoname   = "";
        std::string Datei_Name        = "";
        std::string Datei_Kontonummer = "";
        std::string Datei_KontoStand  = "";
        std::string Datei_Zeile       = "";
        int Einzahlungswert           = 0;

        std::cout << "Kontoname: ";
        std::cin >> Typed_Kontoname;
        std::cout << "Kontonummer: ";
        std::cin >> Typed_Kontonummer;
        std::cout << "Einzahlungsbetrag: ";
        std::cin >> Einzahlungswert;

        bool NameGefunden   = false;
        bool NummerGefunden = false;

        while (std::getline(Datei, Datei_Zeile)) {
            if (Datei_Zeile.rfind("Der Konto name lautet : ", 0) == 0)
                Datei_Name = Datei_Zeile.substr(24);
            else if (Datei_Zeile.rfind("Die Kontonummer lautet : ", 0) == 0)
                Datei_Kontonummer = Datei_Zeile.substr(25);

            if (Datei_Name == Typed_Kontoname && Datei_Kontonummer == Typed_Kontonummer) {
                NameGefunden   = true;
                NummerGefunden = true;
            }

            // Nur beim richtigen Konto den Kontostand ändern
            if (NameGefunden && NummerGefunden) {
                if (Datei_Zeile.rfind("Ihr Kontostand lautet :", 0) == 0) {
                    double alter_Stand = std::stod(Datei_Zeile.substr(23));
                    double neuer_Stand = alter_Stand + Einzahlungswert;
                    Datei_Zeile = "Ihr Kontostand lautet :" + std::to_string(neuer_Stand);
                    std::cout << "Neuer Kontostand: " << neuer_Stand << "\n";

                    std::ofstream TransaktionSchreiben("Transaktion.txt",std::ios::app);
                    if (!TransaktionSchreiben) {
                        std::cerr << "Transaktion Daten konnten nicht geladen werden" << std::endl;
                        return;
                    }
                    TransaktionSchreiben << "Name :" << Datei_Name;
                    TransaktionSchreiben << "Kontonummer :" << Datei_Kontonummer << std::endl;
                    TransaktionSchreiben << "Alter Kontostand :" << alter_Stand << std::endl;
                    TransaktionSchreiben << "Neuer Kontostand :" << neuer_Stand << std::endl;
                    TransaktionSchreiben << "Einzahlungs wert :" << Einzahlungswert << std::endl;
                    TransaktionSchreiben << "----------------------" << std::endl;
                    TransaktionSchreiben.close();

                    NameGefunden   = false; // Reset für nächstes Konto
                    NummerGefunden = false;
                }
            }

            alleZeilen.push_back(Datei_Zeile); // ← jede Zeile speichern
        }
        Datei.close();

        // Neu schreiben
        std::ofstream DateiSchreiben("KontoDaten.txt");
        for (const std::string& z : alleZeilen) {
            DateiSchreiben << z << "\n";
        }
        DateiSchreiben.close();
    }

    void Abheben() {
        std::ifstream Datei("KontoDaten.txt");
        if (!Datei) {
            std::cerr << "Ihre Konto Datei konnte nicht geladen werden" << std::endl;
            return;
        }

        std::string Datei_Name;
        std::string Datei_Passcode;
        std::string Datei_Kontonummer;
        std::string Datei_KontoStand;
        std::string Datei_Zeile;

        double AlterKontoStand = 0.00;

        std::string Typed_Kontoname;
        std::string Typed_Kontonummer;
        std::string Typed_passcode;

        std::cout << "Bitte geben sie ihren Kontonamen ein :" << std::endl;
        std::cin >> Typed_Kontoname;

        std::cout << "Bitte geben sie ihre Kontonummer ein :" << std::endl;
        std::cin >> Typed_Kontonummer;

        std::cout << "Bitte geben sie den passcode dazu ein :" << std::endl;
        std::cin >> Typed_passcode;

        Typed_passcode = std::to_string(starthashing(Typed_passcode));

        int zeile = 0;
        double Abheben = 0;
        std::vector<std::string> alleZeilen;



        while (std::getline(Datei, Datei_Zeile)) {
            zeile++;
            if (Datei_Zeile.rfind("Der Konto name lautet : ",0)==0)
                Datei_Name = Datei_Zeile.substr(24);
            else if (Datei_Zeile.rfind("Das Konto passcode lautet : ",0)==0)
                Datei_Passcode = Datei_Zeile.substr(29);
            else if (Datei_Zeile.rfind("Die Kontonummer lautet : ",0)==0)
                Datei_Kontonummer = Datei_Zeile.substr(25);
            if (!Datei_Name.empty() && !Datei_Passcode.empty() && !Datei_Kontonummer.empty()) {
                if (Datei_Name == Typed_Kontoname && Datei_Passcode == Typed_passcode && Datei_Kontonummer == Typed_Kontonummer) {
                    if (Datei_Zeile.rfind("Ihr Kontostand lautet :", 0) == 0) {
                        std::cout << "Wie viel wollen sie abheben: ";
                        std::cin >> Abheben;
                        KontoStand = std::stod(Datei_Zeile.substr(23));
                        double Alterkontostand = std::stod(Datei_Zeile.substr(23));
                        if (Abheben > KontoStand) {
                            std::cout << "Nicht genug Guthaben!\n";
                        } else {

                            KontoStand -= Abheben;
                            Datei_Zeile = "Ihr Kontostand lautet :" + std::to_string(KontoStand);
                            std::cout << "Neuer Kontostand: " << KontoStand << "\n";

                            std::ofstream Transaktionschreiben("Transaktion.txt",std::ios::app);
                            if (!Transaktionschreiben) {
                                std::cerr << "Transaktion ist fehlgeschlagen" << std::endl;
                                return;
                            }
                            Transaktionschreiben << "Kontoname :" << Datei_Name << std::endl;
                            Transaktionschreiben << "Kontonummer :" << Datei_Kontonummer << std::endl;
                            Transaktionschreiben << "Alter Kontostand :" << Alterkontostand << std::endl;
                            Transaktionschreiben << "Neuer Kontostand :" << KontoStand << std::endl;
                            Transaktionschreiben << "----------------------" << std::endl;
                            Transaktionschreiben.close();
                        }
                    }
                }
            }
            alleZeilen.push_back(Datei_Zeile);
        } // ← while Ende
        Datei.close();
        std::ofstream DateiSchreiben("KontoDaten.txt");
        for (const std::string& z : alleZeilen) {
            DateiSchreiben << z << "\n";
        }
        DateiSchreiben.close();
    }
    void Überweisen() {
        std::string MeinKontnoname, MeinPasscode, MeinKontonummer;
        std::string ZielKontoname, ZielKontonummer;
        double überweisungsbetrag = 0.0;

        std::cout << "Dein Kontoname: ";      std::cin >> MeinKontnoname;
        std::cout << "Dein Passcode: ";       std::cin >> MeinPasscode;
        MeinPasscode = std::to_string(starthashing(MeinPasscode));
        std::cout << "Deine Kontonummer: ";   std::cin >> MeinKontonummer;
        std::cout << "Ziel Kontoname: ";      std::cin >> ZielKontoname;
        std::cout << "Ziel Kontonummer: ";    std::cin >> ZielKontonummer;
        std::cout << "Betrag: ";              std::cin >> überweisungsbetrag;

        // ── Schleife 1: Mein Konto abziehen ──
        std::vector<std::string> alleZeilen;
        std::string Datei_Zeile, DateiName, DateiPasscode, DateiNummer;
        bool gefunden = false;

        std::ifstream Lesen("KontoDaten.txt");
        if (!Lesen) { std::cerr << "Datei nicht gefunden\n"; return; }
        while (std::getline(Lesen, Datei_Zeile)) {
            if (Datei_Zeile.rfind("Der Konto name lautet : ", 0) == 0)
                DateiName = Datei_Zeile.substr(24);
            else if (Datei_Zeile.rfind("Das Konto passcode lautet : ", 0) == 0)
                DateiPasscode = Datei_Zeile.substr(29);
            else if (Datei_Zeile.rfind("Die Kontonummer lautet : ", 0) == 0)
                DateiNummer = Datei_Zeile.substr(25);
            if (DateiName == MeinKontnoname && DateiPasscode == MeinPasscode && DateiNummer == MeinKontonummer)
                gefunden = true;
            if (gefunden && Datei_Zeile.rfind("Ihr Kontostand lautet :", 0) == 0) {
                double stand = std::stod(Datei_Zeile.substr(23)) - überweisungsbetrag;
                double alterStand = std::stod(Datei_Zeile.substr(23));
                double neuerStand = alterStand - überweisungsbetrag;
                Datei_Zeile = "Ihr Kontostand lautet :" + std::to_string(stand);
                gefunden = false;

                std::ofstream Transaktionschreiben("Transaktion.txt",std::ios::app);
                if (!Transaktionschreiben) {
                    std::cerr << "Transaktionschreiben nicht gefunden\n"; return;
                }


                Transaktionschreiben << "Kontoname :" << MeinKontnoname << std::endl;
                Transaktionschreiben << "Kontonummer :" << MeinKontonummer << std::endl;
                Transaktionschreiben <<  "Alter Kontostand :" << alterStand << std::endl;
                Transaktionschreiben << "Neuer Kontostand :" << neuerStand << std::endl;
                Transaktionschreiben.close();

            }
            alleZeilen.push_back(Datei_Zeile);
        }
        Lesen.close();
        std::ofstream Schreiben("KontoDaten.txt");
        for (const std::string& z : alleZeilen) Schreiben << z << "\n";
        Schreiben.close();

        // ── Schleife 2: Ziel Konto addieren ──
        alleZeilen.clear();
        DateiName = ""; DateiNummer = ""; gefunden = false;

        std::ifstream Lesen2("KontoDaten.txt");
        while (std::getline(Lesen2, Datei_Zeile)) {
            if (Datei_Zeile.rfind("Der Konto name lautet : ", 0) == 0)
                DateiName = Datei_Zeile.substr(24);
            else if (Datei_Zeile.rfind("Die Kontonummer lautet : ", 0) == 0)
                DateiNummer = Datei_Zeile.substr(25);
            if (DateiName == ZielKontoname && DateiNummer == ZielKontonummer)
                gefunden = true;
            if (gefunden && Datei_Zeile.rfind("Ihr Kontostand lautet :", 0) == 0) {
                double stand = std::stod(Datei_Zeile.substr(23)) + überweisungsbetrag;
                double alterStand = std::stod(Datei_Zeile.substr(23));
                double neuerStand = alterStand + überweisungsbetrag;
                Datei_Zeile = "Ihr Kontostand lautet :" + std::to_string(stand);
                gefunden = false;
                std::ofstream Transaktionschreiben("Transaktion.txt",std::ios::app);
                if (!Transaktionschreiben) {
                    std::cerr << "Transaktionschreiben nicht gefunden\n"; return;
                }


                Transaktionschreiben << "Kontoname :" << MeinKontnoname << std::endl;
                Transaktionschreiben << "Kontonummer :" << MeinKontonummer << std::endl;
                Transaktionschreiben <<  "Alter Kontostand :" <<alterStand << std::endl;
                Transaktionschreiben <<  "Neuer Kontostand :" << neuerStand << std::endl;
                Transaktionschreiben.close();

            }
            alleZeilen.push_back(Datei_Zeile);
        }
        Lesen2.close();
        std::ofstream Schreiben2("KontoDaten.txt");
        for (const std::string& z : alleZeilen) Schreiben2 << z << "\n";
        Schreiben2.close();

        std::cout << "Überweisung erfolgreich!\n";
    }
    void Kontoauszug() {
        std::string KontoName, KontoPasscode, KontoNummer, AlterKontostand,NeuerKontoStand;
        std::string TypedKontoname, TypedKontoPasscode, TypedKontoNummer;

        std::cout << "Geben sie Konto namen ein"; std::cin >> TypedKontoname;
        std::cout << "Geben sie ihr Konton passcode ein";  std::cin >> KontoPasscode;
        std::cout << "Geben sie ihre Kontonummer ein "; std::cin >> TypedKontoNummer;

        TypedKontoPasscode = std::to_string(starthashing(TypedKontoPasscode));

        std::vector<std::string> alleZeilen;

        std::string DateiZeile;

        std::ifstream TransaktionLesen("Transaktion.txt");
         if (!TransaktionLesen) {
             std::cerr << "Transaktion konnten nicht gelsen werden \n";
             return;
         }
        while (std::getline(TransaktionLesen, DateiZeile)) {
            if (DateiZeile.rfind("Kontoname :",0)==0)
                KontoName = DateiZeile.substr(12);
            else if (DateiZeile.rfind("Kontonummer :",0)==0)
                KontoNummer = DateiZeile.substr(13);
            else if (DateiZeile.rfind("Alter Kontostand :",0)==0)
                AlterKontostand = DateiZeile.substr(19);
            else if (DateiZeile.rfind("Neuer Kontostand :",0)==0)
                NeuerKontoStand = DateiZeile.substr(19);
            if (!KontoName.empty() && !KontoPasscode.empty() && !KontoNummer.empty()) {
                std::cout << "Konto Gefunden" << std::endl;
                if (TypedKontoname == KontoName && TypedKontoNummer == KontoNummer) {
                    std::cout << "Alter Kontostand :" << AlterKontostand << "\n";
                    std::cout << "Neuer Kontostand :" << NeuerKontoStand << "\n";
                    std::cout << "----------------------\n";
                    KontoName = ""; KontoNummer = ""; // Reset für nächsten Eintrag
                };
            }
        }
    };
};
int main() {
    Konto_Erstellen konto;
    int wahl = 0;

    while (true) {
        std::cout << "\n=== Banking System ===\n";
        std::cout << "1. Registrieren\n";
        std::cout << "2. Login\n";
        std::cout << "3. Einzahlen\n";
        std::cout << "4. Abheben\n";
        std::cout << "5. Ueberweisen\n";
        std::cout << "6. Kontoauszug\n";
        std::cout << "7. Beenden\n";
        std::cout << "Wahl: ";
        std::cin >> wahl;

        if (wahl == 1)      konto.Registrieren();
        else if (wahl == 2) konto.Login();
        else if (wahl == 3) konto.Einzahlen();
        else if (wahl == 4) konto.Abheben();
        else if (wahl == 5) konto.Überweisen();
        else if (wahl == 6) konto.Kontoauszug();
        else if (wahl == 7) break;
        else std::cout << "Ungueltige Eingabe!\n";
    }

    return 0;
}