# Arquitetura de Software do Quantum Vacuum Simulation Environment (QVSE)

**Versão:** 1.0
**Data:** 2025-10-19
**Autor:** Jules, Arquiteto do Sistema

## 1. Visão Geral

Este documento detalha a arquitetura de software do QVSE. O design visa a modularidade, a clareza das interfaces e a escalabilidade, em alinhamento com os princípios de rigor científico e reprodutibilidade definidos no manifesto do projeto. A arquitetura foi projetada para ser implementada na infraestrutura de HPC da Microsoft Azure, conforme a decisão documentada em `docs/Infraestrutura_HPC_v1.0.md`.

## 2. Stack Tecnológico

O stack tecnológico foi selecionado para otimizar a performance dos cálculos numéricos e, ao mesmo tempo, oferecer uma experiência de desenvolvimento e orquestração moderna e eficiente.

-   **Linguagem dos Solvers:** **C++20**
    -   **Justificativa:** Performance máxima para os cálculos de simulação, que são o coração do sistema. O C++20 oferece recursos modernos que permitem um código expressivo e de alta performance.
-   **Linguagem de Orquestração:** **Python 3.12**
    -   **Justificativa:** Python é a linguagem padrão para a comunidade científica e oferece um vasto ecossistema de bibliotecas para análise de dados, visualização e orquestração de *workflows*. Será utilizada para preparar, executar e pós-processar as simulações.
-   **Paralelismo e Distribuição:** **OpenMPI**
    -   **Justificativa:** É o padrão de fato para a computação distribuída em clusters de HPC. Será utilizado para coordenar a execução dos *solvers* de C++ em múltiplos nós.
-   **Bibliotecas Científicas Chave:**
    -   **QuTiP:** Utilizada no ambiente Python para a prototipagem de simulações quânticas e validação de resultados.
    -   **Eigen:** Uma biblioteca de C++ para álgebra linear, que será a base para as implementações de nossos *solvers*.

## 3. Design das APIs dos Módulos

A simulação do QVSE é dividida em módulos independentes, cada um com uma responsabilidade clara. A comunicação entre eles é feita através de APIs bem definidas, que operam principalmente sobre arquivos em formatos padronizados (como HDF5) para desacoplar a execução.

### 3.1. Vacuum Modeler

-   **Responsabilidade:** Gera o estado inicial do vácuo quântico.
-   **Assinatura da API (Conceitual):**
    ```cpp
    // Gera o estado do vácuo e o salva em um arquivo HDF5
    void generate_vacuum_state(
        const std::string& output_path,
        const VacuumParameters& params
    );
    ```
-   **Entradas:** Parâmetros da simulação (energia, dimensões, etc.).
-   **Saídas:** Um arquivo HDF5 contendo a representação matemática do estado do vácuo.

### 3.2. Atom State Solver

-   **Responsabilidade:** Calcula a evolução do estado do átomo interagindo com o vácuo.
-   **Assinatura da API (Conceitual):**
    ```cpp
    // Executa a simulação da evolução do átomo
    void solve_atom_state_evolution(
        const std::string& vacuum_state_path,
        const std::string& output_path,
        const AtomParameters& params
    );
    ```
-   **Entradas:**
    -   Caminho para o arquivo HDF5 do estado do vácuo.
    -   Parâmetros do átomo e da simulação.
-   **Saídas:** Um arquivo HDF5 com a série temporal da evolução do estado do átomo.

### 3.3. Energy Gain Analyzer

-   **Responsabilidade:** Analisa os resultados da simulação para calcular o balanço energético.
-   **Assinatura da API (Conceitual, em Python):**
    ```python
    # Analisa os resultados e gera um relatório
    def analyze_energy_gain(
        simulation_output_path: str,
        report_path: str
    ) -> EnergyGainReport:
    ```
-   **Entradas:** Caminho para o arquivo de saída do `Atom State Solver`.
-   **Saídas:** Um relatório (em formato JSON ou similar) com o balanço de energia e outras métricas relevantes.

## 4. Fluxo de Dados

O fluxo de dados da simulação é orquestrado por um *script* de Python que invoca os diferentes módulos na sequência correta. O diagrama a seguir ilustra este fluxo.

```mermaid
graph TD
    A[Início: Script de Orquestração Python] --> B{1. Invoca Vacuum Modeler};
    B --> C[Salva vacuum_state.hdf5];
    C --> D{2. Invoca Atom State Solver};
    D --> E[Salva atom_evolution.hdf5];
    E --> F{3. Invoca Energy Gain Analyzer};
    F --> G[Gera energy_report.json];
    G --> H[Fim: Resultados Consolidados];
```

## 5. Conclusão

Esta arquitetura modular e baseada em arquivos permite o desenvolvimento e a validação independentes de cada componente do sistema de simulação. A clareza das interfaces e a escolha de um stack tecnológico comprovado fornecem uma base sólida para a Fase B do projeto QVSE.
