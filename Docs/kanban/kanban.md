# SIMITAR

---

<!-- wip: 10 -->

---

## 🏁 Feito

#### ✅🎬🩺 Clonar e diagnosticar o build quebrado

Clonado em 2026-12-22 em `~/Workspace/Research/Simitar` (registrado em `PC/current.yml`; remote SSH). O kanban
foi movido para `Docs/kanban` do repositório, com link simbólico em `PersonalProjects/Kanban/Projects/simitar`.

**Achados:**
- `master` (último commit `48ced11`, 2020-09-02); 1,1 GB, com binários versionados (`libsimitar.a`, `obj/`,
  executáveis, `__pycache__`).
- Build por Makefiles por componente (`libsimitar`, `trace-analyzer`, `simitar-gen`), orquestrados por `build.py`
  com `sudo apt-get`. Faltam `libarmadillo-dev`, `libsqlite3-dev`, `librapidxml-dev`, `libtclap-dev`,
  `liblapack-dev`/`libblas-dev`; libtins 4.5 e libpcap já instalados. plog e rapidxml em `deps/` como tarball.
- `build.py` usa `from imp import find_module` (removido no Python 3.12) e o módulo `apt`; o sniffer precisa de
  `pyshark`, `fnvhash`, `termcolor`.
- Branch `bugfix/pcap-overflow` (3 commits, 2020-09-07): move as listas grandes de `DataProcessor::calculate_v2`
  para o heap, adiciona logs; parou na "parte 1" do Valgrind.
- Modelos XML prontos em `data/xml/` (ex.: `lgw10s.sec.xml`) permitem testar o `simitar-gen` sem o sniffer.

**Desdobramentos (cards próprios):** build em CMake, Python em uv, fix do pcap-overflow; limpeza dos binários no
card de release.

---

## 🚧 Em andamento / próximo imediato

#### 🟡🎬🏗️ Migrar o build para CMake

Substituir os Makefiles e o `build.py` (que instala pacotes com `sudo apt-get`) por CMake, como no OpenLiTGen e no
CppTools.

- Header-only e pequenas (plog, rapidxml, tclap) via `FetchContent` ou a cópia em `deps/`, sem instalação no sistema.
- Do sistema, via `find_package`/`pkg-config`, com mensagem clara quando faltar: sqlite3, libpcap, libtins,
  armadillo (+ lapack/blas). Lista dos pacotes apt num arquivo versionado (ver o card de dependências do
  PersonalProjects).
- Targets: `libsimitar` (estática), `trace-analyzer`, `simitar-gen`; build fora da árvore (`build/`), sem paths
  absolutos; `simitar-workspace-config.sh` deixa de ser necessário ou vira relativo.
- Corrigir o que o g++ atual reclamar.

---

## 📋 Backlog

#### ⬜🎬⚙️ Gerador libtins consumindo os modelos estocásticos

Pendência nunca implementada: o gerador de tráfego via libtins não consome os modelos estocásticos.

**Diagnóstico (2026-12-22):** o laço on/off de `DummyFlow::flowStart` chama `flowGenerate` uma vez por período on,
passando o `npackets` daquele período. O `TinsFlow::flowGenerate` não usa esse argumento: envia
`getNpacketsMode1()` + `getNpacketsMode2()`, o total do fluxo inteiro, em rajada, com tamanho fixo (`param1` do
primeiro modelo de cada modo) e sem intervalo entre pacotes. Com k períodos on, o fluxo sai com k vezes os pacotes
capturados. Os modelos de inter-departure (`getInterDepertureTimeModel(i)`, já ordenados por AIC ou BIC,
`--criterion` do trace-analyzer) só são usados pelo `DitgFlow`.

**Decisões (2026-12-23):**
- Em cada período on, sortear os intervalos do melhor modelo (posição 0) e os tamanhos dos modelos de cada modo,
  com seed reprodutível.
- **Timing:** `sleep` não é confiável para intervalos curtos. Usar `select()` com timeout ou polling puro (busy-wait
  num relógio monotônico); avaliar um híbrido (dormir até perto do alvo e terminar em polling).
- **Custo do sorteio:** o tempo gasto sorteando e enviando é contabilizado; a janela on é estendida por esse atraso,
  em vez de comprimir os intervalos.
- **Modelo gera menos pacotes que o `npackets` do período:** o modelo descreve a distribuição do fluxo inteiro, não
  um recorte curto. Aceito como perda consciente da modelagem ("a vida é dura"): a janela termina no tempo on
  (estendido) e os pacotes que não couberem não são enviados. Registrar a contagem enviada x esperada no log.

#### ⬜🎬🤔 Avaliar a modelagem on/off

Pendência nunca implementada: modelagem on/off dos fluxos.

**Situação atual (2026-12-22):** o on/off já existe como **replay**: o trace-analyzer corta cada fluxo em períodos on
e off (`--session-cut-time`, `--min-on-time`) e grava os tempos empíricos no XML; `DummyFlow::flowStart` os repete em
ordem. O que falta é ajustar distribuições aos tempos on e off (escolhidas por AIC/BIC, como as inter-departure), o
análogo das sessões e do `T_is` do LiTGen.

**Lição do OpenLiTGen:** no teste memoryless, trocar os níveis de sessão por exponenciais quase não mudou o
espectro; o que manda é o nível de pacotes.

**Decisão (2026-12-23):** prioridade abaixo do gerador libtins; fica no backlog. No futuro, implementar os dois casos
(replay empírico x distribuições ajustadas) e medir o impacto, como no teste memoryless do OpenLiTGen.

#### ⬜🎬📦 Release final e arquivamento

Depois dos demais cards do épico: README atualizado, release notes no padrão `Style/ReleaseNotes.md`, versão
final com tag e um aviso de projeto encerrado (arquivado), apontando para os sucessores (OpenLiTGen e Gan-Tg).

**Limpeza (decidido em 2026-12-23):** tirar do git os binários versionados (`libsimitar.a`, `obj/`, executáveis,
`__pycache__`) e cobri-los no `.gitignore`. Só remoção da árvore atual (sem reescrever o histórico, a menos que se
decida o contrário).

#### ⬜🎬🐍 Migrar o Python para uv

Migrar o sniffer e os scripts Python para uv: `pyproject.toml` com `pyshark`, `fnvhash`, `termcolor`, `numpy`,
`rstr`, lockfile, e execução por `uv run`. Remove a dependência do `build.py` em `imp` (removido no 3.12) e em
`pip3 install` global. tshark continua sendo dependência de sistema (pyshark o usa).

#### ⬜🎬🐛 Concluir o fix do pcap-overflow

Retomar o branch `bugfix/pcap-overflow` (2020-09-07, "scan completo do Valgrind ... PT1"): o trace-analyzer estoura
com pcaps grandes. A parte 1 moveu as listas de `DataProcessor::calculate_v2` da pilha para o heap e adicionou logs
(`PlogMacros.h`), além de um `scripts/more-swap.sh`.

- Rebasear (ou reaplicar só o código, sem os binários e `__pycache__` commitados) sobre o build novo.
- Reproduzir com um pcap grande (ex.: a captura LAN usada no OpenLiTGen), rodar Valgrind/ASan e terminar a "parte 2".
- Preferir `std::vector`/RAII a `new` manuais (a parte 1 usa ponteiros crus sem `delete` visível); conferir também
  `calculate` (v1), que tem as mesmas listas.

---

## 🧊 Idea Pool

---

## 🗒️ Notas e Observações

(nada ainda)
