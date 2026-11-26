#include "mainplotador.h"
#include "./ui_mainplotador.h"
#include <cmath>
#include <QCoreApplication>
#include <QMessageBox>
#include <QLabel>
#include <QPixmap>
#include <QPainter>
#include <stdexcept>
#include <QPen>
#include <QStatusBar>


MainPlotador::MainPlotador(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainPlotador),
    lehFuncao(new LehFuncao(this)),
    grafico(new Grafico(this))
{
    ui->setupUi(this);
    // adiciona o grafico na interface
    ui->horizontalLayout->insertWidget(0, grafico);
    // conecta os sinais e slots
    connect(lehFuncao, &LehFuncao::signIncluirFuncao,
            this, &MainPlotador::slotIncluirFuncao);

    connect(grafico, &Grafico::signGraficoClicked,
            this, &MainPlotador::slotGraficoClicked);
    // configuracoes da tabela de funcoes
    ui->tableFuncoes->setStyleSheet(
        "QHeaderView::section {background-color: lightgray;}"
        );

    ui->tableFuncoes->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::ResizeToContents
        );

    ui->tableFuncoes->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::Stretch
        );

    ui->tableFuncoes->setHorizontalHeaderLabels(
        QStringList() << "COR" << "FUNCAO"
        );

    grafico->setLimites(ui->spinMinX->value(),
                        ui->spinMaxX->value(),
                        ui->spinExpX->value(),
                        ui->spinMinY->value(),
                        ui->spinMaxY->value(),
                        ui->spinExpY->value());

    desenharGrafico();
}

MainPlotador::~MainPlotador()
{
    delete ui;
}

void MainPlotador::on_spinMinX_valueChanged(int arg1)
{
    ui->spinMaxX->setMinimum(arg1 + 1);

    grafico->setLimites(ui->spinMinX->value(),
                        ui->spinMaxX->value(),
                        ui->spinExpX->value(),
                        ui->spinMinY->value(),
                        ui->spinMaxY->value(),
                        ui->spinExpY->value());

    desenharGrafico();
}

void MainPlotador::on_spinMaxX_valueChanged(int arg1)
{
    ui->spinMinX->setMaximum(arg1 - 1);

    grafico->setLimites(ui->spinMinX->value(),
                        ui->spinMaxX->value(),
                        ui->spinExpX->value(),
                        ui->spinMinY->value(),
                        ui->spinMaxY->value(),
                        ui->spinExpY->value());

    desenharGrafico();
}

void MainPlotador::on_spinExpX_valueChanged(int)
{
    grafico->setLimites(ui->spinMinX->value(),
                        ui->spinMaxX->value(),
                        ui->spinExpX->value(),
                        ui->spinMinY->value(),
                        ui->spinMaxY->value(),
                        ui->spinExpY->value());

    desenharGrafico();
}

void MainPlotador::on_spinMinY_valueChanged(int arg1)
{
    ui->spinMaxY->setMinimum(arg1 + 1);

    grafico->setLimites(ui->spinMinX->value(),
                        ui->spinMaxX->value(),
                        ui->spinExpX->value(),
                        ui->spinMinY->value(),
                        ui->spinMaxY->value(),
                        ui->spinExpY->value());

    desenharGrafico();
}

void MainPlotador::on_spinMaxY_valueChanged(int arg1)
{
    ui->spinMinY->setMaximum(arg1 - 1);

    grafico->setLimites(ui->spinMinX->value(),
                        ui->spinMaxX->value(),
                        ui->spinExpX->value(),
                        ui->spinMinY->value(),
                        ui->spinMaxY->value(),
                        ui->spinExpY->value());

    desenharGrafico();
}

void MainPlotador::on_spinExpY_valueChanged(int)
{
    grafico->setLimites(ui->spinMinX->value(),
                        ui->spinMaxX->value(),
                        ui->spinExpX->value(),
                        ui->spinMinY->value(),
                        ui->spinMaxY->value(),
                        ui->spinExpY->value());

    desenharGrafico();
}

void MainPlotador::on_pushApagar_clicked()
{
    grafico->clearFuncoes();

    exibirFuncoes();
    desenharGrafico();
}


void MainPlotador::on_actionFun_o_triggered()
{
    lehFuncao->clear();
    // abre a janela para adicionar funcao
    lehFuncao->show();
}

void MainPlotador::on_actionApagar_triggered()
{
    on_pushApagar_clicked();
}

void MainPlotador::on_actionSair_triggered()
{
    QCoreApplication::quit();
}

void MainPlotador::exibirFuncoes()
{
    ui->tableFuncoes->clearContents();
    ui->tableFuncoes->setRowCount(grafico->size());

    QLabel* prov;
    QPixmap img(20,20);

    for(unsigned int k=0; k<grafico->size(); k++)
    {
        img.fill(grafico->getCor(k));

        prov = new QLabel;
        prov->setAlignment(Qt::AlignCenter);
        prov->setPixmap(img);
        ui->tableFuncoes->setCellWidget(k, 0, prov);

        prov = new QLabel;
        prov->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
        prov->setWordWrap(true);
        prov->setText(QString::fromStdString(grafico->getEval(k).getText()));
        ui->tableFuncoes->setCellWidget(k, 1, prov);
    }
}

void MainPlotador::desenharGrafico()
{
    grafico->desenharGrafico();
}

void MainPlotador::slotIncluirFuncao(QString funcao, QColor cor)
{
    try
    {
        grafico->pushFuncao(funcao, cor);

        exibirFuncoes();
        desenharGrafico();
    }
    // trata erro caso a funcao seja invalida
    catch(std::invalid_argument& E)
    {
        QMessageBox::critical(
            this,
            "Funcao invalida",
            "Erro na funcao: " + QString::fromStdString(E.what())
            );
    }
}

void MainPlotador::slotGraficoClicked(double x, double y)
{
    // mostra as coordenadas clicadas na barra de status
    QString texto = QString("X=%1 Y=%2").arg(x).arg(y);

    statusBar()->showMessage(texto, 2000);
}
