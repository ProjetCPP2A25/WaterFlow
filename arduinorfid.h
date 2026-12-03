#pragma once
#include <QObject>
#include <QSerialPort>
#include <QStringList>

// Liaison série Qt <-> Arduino (lecteur RFID RC522).
//
// Protocole (une ligne de texte terminée par '\n', 9600 bauds) :
//   Arduino -> Qt : "PRET"                    l'Arduino a démarré
//                   "UID:04A1B2C3"            une carte a été passée (UID en hexadécimal)
//   Qt -> Arduino : "OK|Ali BEN SALAH|DISPONIBLE"      LED verte + bip court
//                   "OCC|Ali BEN SALAH|LIVRAISON 12"   LED orange (rouge + verte) : déjà en livraison
//                   "ABS|Karim MEJRI|EN CONGE"         LED rouge : livreur pas en service
//                   "INC|CARTE INCONNUE|04A1B2C3"      LED rouge + 3 bips : carte non associée
class ArduinoRfid : public QObject
{
    Q_OBJECT
public:
    explicit ArduinoRfid(QObject *parent = nullptr);
    ~ArduinoRfid();

    static QStringList portsDisponibles();     // "COM3", "COM5", ...
    static QString portArduinoDetecte();       // port d'une carte Arduino (ou clone CH340), sinon ""

    bool connecter(const QString &nomPort);
    void deconnecter();
    bool estConnecte() const;
    QString port() const;

    // Envoie la réponse à afficher sur l'Arduino (LCD / LED / buzzer)
    void repondre(const QString &code, const QString &ligne1, const QString &ligne2);

signals:
    void carteLue(const QString &uid);
    void etatChange(bool connecte, const QString &message);

private slots:
    void lire();
    void erreur(QSerialPort::SerialPortError e);

private:
    static QString sansAccents(const QString &s);   // l'écran LCD n'affiche pas les accents
    QSerialPort m_serie;
    QByteArray m_tampon;
};
