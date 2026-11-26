#ifndef GRAFICO_H
#define GRAFICO_H

#include <QLabel>
#include <QColor>
#include <vector>
#include "evaluator.h"
#include <QResizeEvent>
#include <QFrame>
#include <QSizePolicy>
#include <QMouseEvent>

// classe responsavel pela plotagem do grafico
// herda de QLabel para exibir o grafico e tratar eventos
class Grafico : public QLabel
{
    Q_OBJECT

public:
    explicit Grafico(QWidget *parent = nullptr);

    bool empty() const;
    size_t size() const;

    const Evaluator& getEval(int i) const;
    const QColor& getCor(int i) const;
    // adiciona uma nova funcao e sua respectiva cor
    void pushFuncao(QString Funcao, QColor Cor);

    void clearFuncoes();
    // define os limites dos eixos do grafico
    void setLimites(int MinX, int MaxX, int ExpX,
                    int MinY, int MaxY, int ExpY);

    void desenharGrafico();

signals:
    void signGraficoClicked(double x, double y);

private:
    // funcoes de conversao entre coordenadas matematicas e coordenadas da imagem
    double convXtoJ(double X) const;
    double convYtoI(double Y) const;
    double convJtoX(double J) const;
    double convItoY(double I) const;

    std::vector<Evaluator> eval;
    std::vector<QColor> cor;

    int largura, altura;

    double minX, maxX;
    double minY, maxY;

    int nMarcX, nMarcY;
    // chamado quando o grafico eh redimensionado
    void resizeEvent(QResizeEvent *event) override;
    // chamado quando ocorre clique no grafico
    void mouseReleaseEvent(QMouseEvent *event) override;
};

#endif // GRAFICO_H