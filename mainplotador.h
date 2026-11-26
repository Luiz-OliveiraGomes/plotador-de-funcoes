#ifndef MAINPLOTADOR_H
#define MAINPLOTADOR_H

#include <QMainWindow>
#include <vector>
#include <QColor>
#include <QHeaderView>
#include "evaluator.h"
#include "lehfuncao.h"
#include "grafico.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainPlotador;
}
QT_END_NAMESPACE

class MainPlotador : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainPlotador(QWidget *parent = nullptr);
    ~MainPlotador() override;

private slots:
    void on_spinMinX_valueChanged(int arg1);

    void on_spinMinY_valueChanged(int arg1);

    void on_spinMaxX_valueChanged(int arg1);

    void on_spinExpX_valueChanged(int arg1);

    void on_spinExpY_valueChanged(int arg1);
    // apaga todas as funcoes do grafico
    void on_pushApagar_clicked();

    void on_actionFun_o_triggered();

    void on_actionSair_triggered();

    void on_actionApagar_triggered();

    void on_spinMaxY_valueChanged(int arg1);
    // recebe a funcao digitada pelo usuario
    void slotIncluirFuncao(QString funcao, QColor cor);
    // recebe as coordenadas do clique no grafico
    void slotGraficoClicked(double x, double y);

private:
    Ui::MainPlotador *ui;

    void exibirFuncoes();
    void desenharGrafico();
    // janela usada para ler novas funcoes
    LehFuncao *lehFuncao;

    Grafico* grafico;
};
#endif // MAINPLOTADOR_H
