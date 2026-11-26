# Plotador de Funções

**C++17 · Qt 6 · CMake**

Aplicação desktop em C++ e Qt para visualizar gráficos de funções. É possível adicionar expressões, definir a cor de cada curva e ajustar a região mostrada no plano cartesiano.

<p align="center">
  <img src="docs/img/exemplo-de-funcoes.png" alt="Parábola x ao quadrado e seno de x em um mesmo gráfico" width="880">
</p>

Gráfico ilustrativo das expressões que podem ser inseridas no aplicativo.

## Funcionalidades

- `mainplotador.*` contém a janela principal e os controles do gráfico.
- `lehfuncao.*` contém o diálogo para inserir uma expressão.
- `grafico.*` calcula os pontos e desenha as curvas.
- `evaluator.*` interpreta as expressões matemáticas.

## Como executar

Use **Qt 6 com Qt Widgets**, um compilador **C++17** e **CMake 3.16 ou superior**. Abra `CMakeLists.txt` no Qt Creator, selecione um kit Qt 6 e execute o projeto. Pelo terminal, com o Qt configurado para o CMake, use:

```sh
cmake -S . -B build
cmake --build build --config Release
```

No programa, adicione `x*x` para visualizar uma parábola. Se o CMake não localizar o Qt, configure `CMAKE_PREFIX_PATH` com o caminho do kit instalado.

## Créditos

Projeto de C++ e Qt da UFRN, proposto pelo professor Adelardo Adelino Dantas de Medeiros. A classe `Evaluator` foi fornecida como material da disciplina.
