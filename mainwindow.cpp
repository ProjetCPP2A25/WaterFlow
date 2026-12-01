#include "mainwindow.h"
#include "animwidgets.h"
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextDocument>
#include <QtPrintSupport/QPrinter>
#include <QPageLayout>
#include <QDate>
#include <QHeaderView>
#include <QRegularExpression>

struct Champ {QString nom, etiquette, type;};
static const QVector<Champ> champs = {
    {"nom", QString::fromUtf8("Désignation"), QString::fromUtf8("text")},
    {"type", QString::fromUtf8("Type"), QString::fromUtf8("choice:Pompe|Filtre|Ligne de production|Réservoir|Autre")},
    {"zone", QString::fromUtf8("Atelier / Zone"), QString::fromUtf8("text")},
    {"mise_service", QString::fromUtf8("Date de mise en service"), QString::fromUtf8("date")},
    {"frequence", QString::fromUtf8("Fréquence maintenance (jours)"), QString::fromUtf8("positive")},
    {"derniere_maintenance", QString::fromUtf8("Dernière maintenance"), QString::fromUtf8("date")},
    {"etat", QString::fromUtf8("État"), QString::fromUtf8("choice:En service|En maintenance|Hors service|En panne")},
    {"responsable", QString::fromUtf8("Responsable technique"), QString::fromUtf8("text")}
};
static QLabel *titre(const QString &texte,const QString &style="") {auto *l=new QLabel(texte);l->setWordWrap(true);l->setObjectName(style);return l;}
static QPushButton *bouton(const QString &texte,const QString &style="secondary") {auto *b=new QPushButton(texte);b->setObjectName(style);b->setCursor(Qt::PointingHandCursor);return b;}
static QFrame *carte(const QString &style="panel") {auto *f=new QFrame;f->setObjectName(style);return f;}
MainWindow::MainWindow(QWidget *parent):QMainWindow(parent),ui(new Ui::MainWindow) {
    ui->setupUi(this);
    construireInterface();afficher();statistiques();naviguer(0);
    setWindowTitle("WaterFlow | Équipements & Maintenance | Skandar Mansour");
    setMinimumSize(1050,680);resize(1390,850);
}
MainWindow::~MainWindow(){delete ui;}
void MainWindow::construireInterface(){
    auto *side=ui->sideLayout;side->setContentsMargins(17,26,17,18);side->setSpacing(12);
    side->addWidget(titre("◉ WaterFlow","brand"));side->addWidget(titre("SMART WATER FACTORY","brandSubtitle"));side->addSpacing(32);
    auto *home=bouton("▦  Tableau de bord","nav");auto *records=bouton("▤  Registre && CRUD","nav");auto *insights=bouton("◷  Analyses && alertes","nav");
    for(auto *b:{home,records,insights}){side->addWidget(b);navigation<<b;}
    side->addStretch();side->addWidget(titre("VENCORD  ·  ESPRIT","brandSubtitle"));side->addWidget(titre("Skandar Mansour","brandSubtitle"));
    connect(home,&QPushButton::clicked,this,[this]{naviguer(0);});connect(records,&QPushButton::clicked,this,[this]{naviguer(1);});connect(insights,&QPushButton::clicked,this,[this]{naviguer(2);});
    ui->stackedWidget->addWidget(pageTableauDeBord());ui->stackedWidget->addWidget(pageRegistre());ui->stackedWidget->addWidget(pageAnalyse());
    status=titre("Données locales SQLite · Une connexion partagée","foot");ui->workspaceLayout->addWidget(status);
    QFile css(":/theme.qss");if(css.open(QIODevice::ReadOnly))setStyleSheet(QString::fromUtf8(css.readAll()));
}
QWidget *MainWindow::pageTableauDeBord(){
    auto *w=new QWidget;auto *v=new QVBoxLayout(w);v->setSpacing(12);v->setContentsMargins(0,0,0,0);
    v->addWidget(titre("Équipements & Maintenance","section"));v->addWidget(titre("Tableau de bord opérationnel · Skandar Mansour","muted"));
    auto *row=new QHBoxLayout;QStringList labels={QString::fromUtf8("Équipements"), QString::fromUtf8("En service"), QString::fromUtf8("Pannes / arrêts"), QString::fromUtf8("Maintenance sous 7 jours")};
    for(int i=0;i<4;i++){auto *f=carte("stat");f->setProperty("accent",i);auto *fl=new QVBoxLayout(f);fl->setContentsMargins(18,12,18,12);fl->setSpacing(2);fl->addWidget(titre(labels[i],"statCaption"));stats[i]=titre("0","statNumber");fl->addWidget(stats[i]);row->addWidget(f);}
    v->addLayout(row);
    bandeau=titre("","banner");bandeau->setTextFormat(Qt::PlainText);v->addWidget(bandeau);
    // --- parc animé (défile s'il y a beaucoup d'équipements)
    auto *f=carte();auto *fl=new QVBoxLayout(f);fl->setContentsMargins(16,12,16,14);
    auto *entete=new QHBoxLayout;entete->addWidget(titre("Parc des équipements","cardTitle"),1);
    auto *open=bouton("Ouvrir le registre","primary");entete->addWidget(open);connect(open,&QPushButton::clicked,this,[this]{naviguer(1);});
    fl->addLayout(entete);
    parc=new ParcWidget;auto *defile=new QScrollArea;defile->setWidgetResizable(true);defile->setFrameShape(QFrame::NoFrame);defile->setWidget(parc);
    defile->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);defile->setMinimumHeight(186);
    parc->setObjectName("parc");defile->setObjectName("parcDefile");
    fl->addWidget(defile,1);v->addWidget(f,1);
    // --- répartition par état
    auto *g=carte();auto *gl=new QVBoxLayout(g);gl->setContentsMargins(16,12,16,8);gl->addWidget(titre("Répartition par état","cardTitle"));
    graphique=new EtatsChart;gl->addWidget(graphique);g->setFixedHeight(190);
    v->addWidget(g);return w;
}
QWidget *MainWindow::formulaire(){
    auto *w=new QWidget;auto *v=new QVBoxLayout(w);v->setContentsMargins(20,20,20,20);v->setSpacing(8);
    v->addWidget(titre("Fiche de gestion","section"));v->addWidget(titre("Créer ou modifier une fiche sélectionnée","muted"));
    auto *grid=new QGridLayout;grid->setSpacing(8);int i=0;
    for(const Champ &c:champs){
        auto *caption=titre(c.etiquette);QWidget *field=nullptr;
        if(c.type=="date"){auto *d=new QDateEdit;d->setCalendarPopup(true);d->setDisplayFormat("yyyy-MM-dd");d->setDate(QDate::currentDate());field=d;}
        else if(c.type=="positive"||c.type=="nonnegative"){auto *n=new QSpinBox;n->setRange(c.type=="positive"?1:0,1000000000);field=n;}
        else if(c.type.startsWith("choice:")){auto *combo=new QComboBox;combo->addItems(c.type.mid(7).split('|'));field=combo;}
        else {auto *e=new QLineEdit;e->setPlaceholderText(c.etiquette);field=e;}
        field->setObjectName("champ_"+c.nom);inputs[c.nom]=field;
        int r=(i/2)*2, column=i%2;grid->addWidget(caption,r,column);grid->addWidget(field,r+1,column);i++;
    }
    v->addLayout(grid);
    auto *actions=new QHBoxLayout;auto *save=bouton("Enregistrer","primary");auto *clear=bouton("Réinitialiser");actions->addWidget(save);actions->addWidget(clear);actions->addStretch();v->addLayout(actions);v->addStretch();
    connect(save,&QPushButton::clicked,this,[this]{ajouterModifier();});connect(clear,&QPushButton::clicked,this,[this]{vider();});return w;
}
QWidget *MainWindow::pageRegistre(){
    auto *w=new QWidget;auto *v=new QVBoxLayout(w);v->setSpacing(12);
    v->addWidget(titre("Registre & opérations CRUD","section"));
    auto *filters=new QHBoxLayout;search=new QLineEdit;search->setPlaceholderText("Recherche globale…");search->setClearButtonEnabled(true);
    filter=new QComboBox;filter->addItem("Tous les statuts","");for(const auto &s:QStringList{QString::fromUtf8("En service"), QString::fromUtf8("En maintenance"), QString::fromUtf8("Hors service"), QString::fromUtf8("En panne")})filter->addItem(s,s);
    auto *exportBtn=bouton("Exporter PDF");filters->addWidget(search,2);filters->addWidget(filter);filters->addWidget(exportBtn);v->addLayout(filters);
    auto *split=new QSplitter(Qt::Horizontal);auto *left=carte();auto *ll=new QVBoxLayout(left);ll->setContentsMargins(10,10,10,10);
    table=new QTableView;table->setAlternatingRowColors(true);table->setSortingEnabled(true);table->verticalHeader()->hide();
    table->setSelectionBehavior(QAbstractItemView::SelectRows);table->setSelectionMode(QAbstractItemView::SingleSelection);table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->horizontalHeader()->setStretchLastSection(true);ll->addWidget(table);
    auto *buttons=new QHBoxLayout;auto *edit=bouton("Modifier");auto *del=bouton("Supprimer","danger");auto *event=bouton("Déclarer une panne","primary");
    buttons->addWidget(edit);buttons->addWidget(del);buttons->addWidget(event);buttons->addStretch();ll->addLayout(buttons);
    split->addWidget(left);auto *right=carte();auto *rl=new QVBoxLayout(right);rl->setContentsMargins(0,0,0,0);auto *scroll=new QScrollArea;scroll->setWidgetResizable(true);scroll->setFrameShape(QFrame::NoFrame);scroll->setWidget(formulaire());rl->addWidget(scroll);split->addWidget(right);split->setStretchFactor(0,4);split->setStretchFactor(1,3);v->addWidget(split,1);
    proxy=new QSortFilterProxyModel(this);proxy->setSortCaseSensitivity(Qt::CaseInsensitive);table->setModel(proxy);
    connect(search,&QLineEdit::textChanged,this,[this]{afficher();});connect(filter,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this]{afficher();});
    connect(edit,&QPushButton::clicked,this,[this]{selectionner();});connect(del,&QPushButton::clicked,this,[this]{supprimer();});
    connect(event,&QPushButton::clicked,this,[this]{evenement();});connect(exportBtn,&QPushButton::clicked,this,[this]{pdf();});
    connect(table,&QTableView::doubleClicked,this,[this]{selectionner();});return w;
}
QWidget *MainWindow::pageAnalyse(){
    auto *w=new QWidget;auto *v=new QVBoxLayout(w);v->addWidget(titre("Analyses et alertes","section"));
    auto *f=carte();auto *fl=new QVBoxLayout(f);fl->setContentsMargins(24,24,24,24);
    analysis=titre("","alert");analysis->setTextFormat(Qt::RichText);auto *scroll=new QScrollArea;scroll->setWidgetResizable(true);scroll->setFrameShape(QFrame::NoFrame);scroll->setWidget(analysis);fl->addWidget(scroll);v->addWidget(f,1);
    auto *refresh=bouton("Actualiser l'analyse","primary");v->addWidget(refresh,0,Qt::AlignLeft);connect(refresh,&QPushButton::clicked,this,[this]{statistiques();});return w;
}
void MainWindow::naviguer(int page){
    const bool change=ui->stackedWidget->currentIndex()!=page;
    ui->stackedWidget->setCurrentIndex(page);
    for(int i=0;i<navigation.size();i++){
        navigation[i]->setProperty("active",i==page);
        navigation[i]->style()->unpolish(navigation[i]);navigation[i]->style()->polish(navigation[i]);
    }
    statistiques();
    if(change)fondu(ui->stackedWidget->currentWidget(),280);
}
void MainWindow::afficher(){
    if(!proxy)return;
    auto *nouveau=Equipement::afficher(this,search?search->text():QString(),filter?filter->currentData().toString():QString());
    QStringList headers={"ID"};for(const auto &c:champs)headers<<c.etiquette;
    for(int i=0;i<headers.size();i++)nouveau->setHeaderData(i,Qt::Horizontal,headers[i]);
    proxy->setSourceModel(nouveau);table->resizeColumnsToContents();
    if(source)source->deleteLater();source=nouveau;statistiques();
}
void MainWindow::statistiques(){
    auto values=Equipement::indicateurs();
    for(int i=0;i<4;i++)animerCompteur(stats[i],values.value(QStringList{"total","active","alert","due"}[i],0).toInt());
    actualiserParc();
    if(analysis)analysis->setText(Equipement::analyse());
}
void MainWindow::actualiserParc(){
    if(!parc||!graphique||!bandeau)return;
    // toutes les lignes, sans filtre ; le SQL reste dans la classe Equipement
    QScopedPointer<QSqlQueryModel> modele(Equipement::afficher(nullptr));
    while(modele->canFetchMore())modele->fetchMore();
    const QStringList etats{"En service","En maintenance","Hors service","En panne"};
    QVector<int> nombres(etats.size(),0);
    QVector<ParcWidget::Machine> machines;
    QStringList pannes,retards;
    for(int r=0;r<modele->rowCount();r++){
        const QSqlRecord ligne=modele->record(r);
        ParcWidget::Machine m;
        m.id=ligne.value("id").toInt();m.nom=ligne.value("nom").toString();m.etat=ligne.value("etat").toString();
        m.frequence=ligne.value("frequence").toInt();
        m.derniere=QDate::fromString(ligne.value("derniere_maintenance").toString(),Qt::ISODate);
        const int k=etats.indexOf(m.etat);if(k>=0)nombres[k]++;
        if(m.etat=="En panne")pannes<<m.nom;
        if(m.derniere.isValid()&&m.derniere.addDays(m.frequence)<QDate::currentDate())retards<<m.nom;
        machines<<m;
    }
    // les machines en panne puis les échéances les plus proches en premier
    std::stable_sort(machines.begin(),machines.end(),[](const ParcWidget::Machine &x,const ParcWidget::Machine &y){
        const bool px=x.etat=="En panne",py=y.etat=="En panne";
        if(px!=py)return px;
        return x.derniere.addDays(x.frequence)<y.derniere.addDays(y.frequence);
    });
    parc->setMachines(machines);
    graphique->setData(etats,nombres);

    QStringList alertes;
    if(!pannes.isEmpty())alertes<<"En panne : "+pannes.join(", ");
    if(!retards.isEmpty())alertes<<"Maintenance en retard : "+retards.join(", ");
    const QString texte=alertes.isEmpty()?(machines.isEmpty()?"Aucun équipement enregistré.":"Aucune panne ni maintenance en retard."):alertes.join("   ·   ");
    if(texte!=bandeau->text()){
        bandeau->setText(texte);
        bandeau->setProperty("alerte",!alertes.isEmpty());
        bandeau->style()->unpolish(bandeau);bandeau->style()->polish(bandeau);
        fondu(bandeau,600);
    }
}
QVariant MainWindow::valeur(const QString &champ) const{
    auto *w=inputs.value(champ);if(auto *x=qobject_cast<QLineEdit*>(w))return x->text().trimmed();
    if(auto *x=qobject_cast<QComboBox*>(w))return x->currentText();
    if(auto *x=qobject_cast<QDateEdit*>(w))return x->date().toString(Qt::ISODate);
    if(auto *x=qobject_cast<QSpinBox*>(w))return x->value();return {};
}
void MainWindow::affecter(const QString &champ,const QVariant &value){
    auto *w=inputs.value(champ);if(auto *x=qobject_cast<QLineEdit*>(w))x->setText(value.toString());
    else if(auto *x=qobject_cast<QComboBox*>(w)){int index=x->findText(value.toString());if(index>=0)x->setCurrentIndex(index);}
    else if(auto *x=qobject_cast<QDateEdit*>(w)){auto dt=QDate::fromString(value.toString(),Qt::ISODate);if(dt.isValid())x->setDate(dt);}
    else if(auto *x=qobject_cast<QSpinBox*>(w))x->setValue(value.toInt());
}
void MainWindow::vider(){editingId=-1;for(const auto &c:champs){auto *w=inputs.value(c.nom);
    if(auto *x=qobject_cast<QLineEdit*>(w))x->clear();else if(auto *x=qobject_cast<QComboBox*>(w))x->setCurrentIndex(0);
    else if(auto *x=qobject_cast<QDateEdit*>(w))x->setDate(QDate::currentDate());else if(auto *x=qobject_cast<QSpinBox*>(w))x->setValue(x->minimum());}}
void MainWindow::ajouterModifier(){
    Equipement record;record.id=editingId;
    record.nom = valeur("nom");
    record.type = valeur("type");
    record.zone = valeur("zone");
    record.mise_service = valeur("mise_service");
    record.frequence = valeur("frequence");
    record.derniere_maintenance = valeur("derniere_maintenance");
    record.etat = valeur("etat");
    record.responsable = valeur("responsable");
    if (record.nom.toString().trimmed().isEmpty()) { message(QString::fromUtf8("Désignation : champ obligatoire"), true); return; }

    if (record.zone.toString().trimmed().isEmpty()) { message(QString::fromUtf8("Atelier / Zone : champ obligatoire"), true); return; }




    if (record.responsable.toString().trimmed().isEmpty()) { message(QString::fromUtf8("Responsable technique : champ obligatoire"), true); return; }

    QString err;bool ok=editingId<0?record.ajouter(&err):record.modifier(&err);
    if(!ok){message("Enregistrement impossible : "+err,true);return;}
    vider();afficher();message("Enregistrement effectué.");
}
void MainWindow::selectionner(){
    if(!table->currentIndex().isValid()){message("Sélectionnez une ligne.",true);return;}
    int row=table->currentIndex().row();int id=proxy->index(row,0).data().toInt();Equipement record;QString err;
    if(!Equipement::trouver(id,&record,&err)){message(err,true);return;}
    editingId=id;
    affecter("nom", record.nom);
    affecter("type", record.type);
    affecter("zone", record.zone);
    affecter("mise_service", record.mise_service);
    affecter("frequence", record.frequence);
    affecter("derniere_maintenance", record.derniere_maintenance);
    affecter("etat", record.etat);
    affecter("responsable", record.responsable);
    message("Modification de la fiche #"+QString::number(id));
}
void MainWindow::supprimer(){
    if(!table->currentIndex().isValid()){message("Sélectionnez une ligne.",true);return;}
    int id=proxy->index(table->currentIndex().row(),0).data().toInt();
    if(QMessageBox::question(this,"Confirmation","Supprimer la fiche #"+QString::number(id)+" ?")!=QMessageBox::Yes)return;
    QString err;if(!Equipement::supprimer(id,&err)){message("Suppression impossible : "+err,true);return;}
    vider();afficher();message("Fiche supprimée.");
}
void MainWindow::evenement(){
    if(!table->currentIndex().isValid()){message("Sélectionnez une ligne.",true);return;}
    int id=proxy->index(table->currentIndex().row(),0).data().toInt();
    QString action=QString::fromUtf8("PANNE");
    bool ok=false;QString note=QInputDialog::getText(this,"Journal / suivi","Commentaire / précision",QLineEdit::Normal,QString(),&ok);
    if(!ok||note.trimmed().isEmpty())return;
    QString err;if(!Equipement::journaliser(id,action,note.trimmed(),&err)){message(err,true);return;}
    statistiques();message("Événement enregistré dans le journal.");
}
void MainWindow::pdf(){
    QString path=QFileDialog::getSaveFileName(this,"Export PDF","waterflow_equipements.pdf","PDF (*.pdf)");if(path.isEmpty())return;
    if(!path.endsWith(".pdf",Qt::CaseInsensitive))path+=".pdf";
    QString h="<h1>WaterFlow — Équipements & Maintenance</h1><p>Skandar Mansour — "+QDate::currentDate().toString("dd/MM/yyyy")+"</p><table border='1' cellspacing='0' cellpadding='5'><tr>";
    for(int c=0;c<proxy->columnCount();c++)h+="<th>"+proxy->headerData(c,Qt::Horizontal).toString().toHtmlEscaped()+"</th>";h+="</tr>";
    for(int r=0;r<proxy->rowCount();r++){h+="<tr>";for(int c=0;c<proxy->columnCount();c++)h+="<td>"+proxy->index(r,c).data().toString().toHtmlEscaped()+"</td>";h+="</tr>";}h+="</table>";
    QPrinter p(QPrinter::HighResolution);p.setOutputFormat(QPrinter::PdfFormat);p.setOutputFileName(path);p.setPageOrientation(QPageLayout::Landscape);
    QTextDocument doc;doc.setHtml(h);doc.print(&p);message("PDF exporté : "+path);
}
void MainWindow::message(const QString &msg,bool erreur){if(status){status->setText(msg);status->setStyleSheet(erreur?"color:#D84236":"color:#29865E");}}
