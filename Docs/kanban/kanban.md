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

#### ✅🎬🤔 Avaliar a modelagem on/off

Pendência nunca implementada: modelagem on/off dos fluxos.

**Situação atual:** o on/off existe como **replay**: o trace-analyzer corta cada fluxo em períodos on e off
(`--min-off`, padrão 30 s; `--min-on`, padrão 0,1 s) e grava os tempos empíricos no XML; `DummyFlow::flowStart`
os repete em ordem.

**Decisão (2026-12-23):** não implementar agora; prioridade abaixo do gerador libtins. No futuro, implementar
os dois casos (replay x distribuições ajustadas) e medir o impacto, como no teste memoryless do OpenLiTGen.

**Análise (2026-12-23), sem implementação:**

*Encaixe no código: natural, sem gambiarra.* Cada peça já tem um análogo pronto:
- ajuste: `DataProcessor::fitModelsInterArrival(list<double>)` é genérico (ajusta todas as famílias, ordena por
  AIC/BIC e cai para `constant` abaixo de `--min-pkts`); basta chamá-lo com os vetores de on e de off que o
  `calcOnOff` já produz;
- armazenamento: `NetworkFlow` guarda listas de `StochasticModelFit` (mesmo padrão das inter-departure), e o
  XML já declara rótulos sem uso para isso (`inter_file_times`, `inter_session_times`); a estrutura antiga
  `flowData` tinha até os campos `interFileOn`/`interFileOff`, ou seja, o desenho original previa isso;
- geração: `DummyFlow::flowStart` troca `getSessionOnTime_next()`/`getSessionOffTime_next()` por sorteios.
  Falta definir duas coisas: o critério de parada (hoje é o fim do vetor de off; com modelos seria a duração do
  fluxo) e o número de pacotes de cada período (hoje é o empírico; com modelos, o próprio `TinsFlow` já para no
  fim da janela, então basta não limitar o número de pacotes).
- Custo estimado: dois campos novos no XML, uma estratégia (replay ou modelo) no `flowStart`, uma opção de CLI.

*Dados: é aqui que pesa contra.* Fluxos com pelo menos 30 períodos on (o mínimo para ajustar, `--min-pkts`), em
todos os traces do banco (`data/db/trace.db`):

| Trace | Duração | Fluxos | ≥ 30 períodos (corte 30 s) | ≥ 30 períodos (corte 1 s) | máx. períodos (corte 1 s) |
|---|---|---|---|---|---|
| lgw10s | 10 s | 3351 | 0 | 0 | 7 |
| skype | 323 s | 168 | 0 | 4 | 59 |
| demais (6 traces) | ≤ 11 s | ≤ 19 | 0 | 0 | 5 |

Com o corte padrão, **nenhum** fluxo tem pontos suficientes: o ajuste cairia sempre para `constant` (a média),
perdendo informação em relação ao replay. Mesmo com o corte de 1 s, só 4 fluxos do Skype passam do mínimo.

**Conclusão:** encaixa sem gambiarra, mas, por fluxo, não se justifica estatisticamente com os traces que temos.
Caminhos se for retomado: (1) capturas longas (horas); (2) um modelo **agregado** por classe de fluxo (mesma
aplicação ou porta), ajustado sobre os períodos de muitos fluxos, que é a abordagem do LiTGen para sessões.

#### ✅🎬🐛 Concluir o fix do pcap-overflow

Retomar o branch `bugfix/pcap-overflow` (2020-09-07, "scan completo do Valgrind ... PT1"): o trace-analyzer estoura
com pcaps grandes. A parte 1 moveu as listas de `DataProcessor::calculate_v2` da pilha para o heap e adicionou logs
(`PlogMacros.h`), além de um `scripts/more-swap.sh`.

**Concluído (2026-12-23), `dev/v0.5`:** a causa não era falta de memória, e sim buffers fixos. O branch antigo não
foi reaproveitado.
- `NetworkTrace::writeToFile` fazia `sprintf` em `char[120]`/`char[1000]`; valores longos (`%f` de números grandes,
  listas on/off) estouravam → `buffer overflow detected` (`_FORTIFY_SOURCE`). Reescrito com `snprintf`
  dimensionado e o pool do rapidxml. `lgw10s` (3351 fluxos) agora roda: 5 min 30 s, pico de 34 MB.
- `calcOnOff` montava uma string de debug (log comentado) num `char[1000]` → `stack smashing detected` com mais de
  cerca de 90 períodos (skype com `--min-off 0.05`). Linhas mortas removidas.
- Junto: `SimitarWorkspace` com `std::string`, `pareto-lt` → `pareto-lr`, CDT v1 como padrão, destrutor do
  `NetworkFlow`. Saída do skype idêntica byte a byte à do código original.
- Detalhes: `Docs/technical-report/TechnicalReport.md`, seção 3.3.

#### ✅🎬🐍 Migrar o Python para uv

Migrar o sniffer e os scripts Python para uv: `pyproject.toml` com `pyshark`, `fnvhash`, `termcolor`, `numpy`,
`rstr`, lockfile, e execução por `uv run`. Remove a dependência do `build.py` em `imp` (removido no 3.12) e em
`pip3 install` global. tshark continua sendo dependência de sistema (pyshark o usa).

**Concluído (2026-12-23), `dev/v0.5`:** `SIMITAR/pyproject.toml` + `uv.lock` (pyshark, numpy, fnvhash, termcolor;
grupo `validation` com matplotlib e plotly; `rstr` não era usado). `uv run sniffer/sniffer-cli.py list` funciona no
Python 3.12 (`collections.abc.MutableSet`, escape de docstring). Root só para captura ao vivo.
**Pendente:** testar `sniffer-cli.py new <nome> pcap <arquivo>` quando o tshark estiver instalado.

#### ✅🎬🏗️ Migrar o build para CMake

Substituir os Makefiles e o `build.py` (que instala pacotes com `sudo apt-get`) por CMake, como no OpenLiTGen e no
CppTools.

**Concluído (2026-12-23), `dev/v0.5`:**
- `SIMITAR/CMakeLists.txt`: `cmake -S . -B build && cmake --build build -j`; targets `simitar` (estática),
  `trace-analyzer`, `simitar-gen`, `unity-tests`, `integration-tests`, em `build/bin/`.
- Sistema: SQLite3, Armadillo, libtins via `find_package`/`find_path`, com mensagem nomeando o pacote apt que falta.
  `SIMITAR/apt-packages.txt` (`xargs -a apt-packages.txt sudo apt-get install -y`).
- plog e rapidxml extraídos dos tarballs de `deps/` no build; tclap do sistema ou `FetchContent` (com hash).
- Versão em um lugar só: `project(VERSION 0.5.0.0)` + nome → `utils/Version.h` gerado. `CDT_V2` virou a opção
  `SIMITAR_CDT_V2`.
- `simitar-workspace-config.sh` relativo à própria localização e com `build/bin` no `PATH`; `bin/` com links
  absolutos, `build.py`, Makefiles e `dependences-install.sh` removidos. Build sem warnings.

#### ✅🎬⚙️ Gerador libtins consumindo os modelos estocásticos

Pendência nunca implementada: o gerador de tráfego via libtins não consome os modelos estocásticos.

**Diagnóstico (2026-12-22):** o `TinsFlow::flowGenerate` ignorava o `npackets` do período e enviava, em cada período
on, todos os pacotes do fluxo em rajada, com tamanho fixo e sem intervalo.

**Concluído (2026-12-23), `dev/v0.5`** (decisões e medições: `Docs/technical-report/TechnicalReport.md`, 3.5 e 4):
- Por período on: intervalo sorteado do melhor modelo (AIC/BIC), tamanho do modo sorteado pela proporção capturada
  e do modelo do modo (clamp 1–500 / 501–1514). `core::StochasticSampler` (mt19937_64).
- Seed: `simitar-gen -s/--seed`; seed por fluxo via splitmix64; sem `--seed`, vem do SO e vai para o log.
- Timing: `utils::PreciseTimer`, `select()` até 200 µs antes do alvo e polling depois; horários absolutos.
- Atraso do sorteio/envio estende a janela; tolerância de 1 ms no fim da janela (modelo constante).
- Perda consciente: o que não cabe na janela não é enviado; log "sent X of Y".
- Correções: sem sockets L3 (falhavam em IPv6/UDP); tamanho do header somado por camada (o padding Ethernet deixava
  quadros 18 bytes menores).
- Resultados: 4 fluxos, seed 42: exponencial 794/802, normal 498/500 (média dentro de 2%); `lgw10s` completo,
  seed 7: 83,3% dos pacotes, mais de 98% nos modelos leves, mas `pareto-ml` 27% e `weibull` 8,8% (ver o card de
  caudas pesadas).

#### ✅🎬🗂️ Organizar a libsimitar em namespaces

Organizar os .h/.cpp da `libsimitar` em namespaces, para facilitar a análise (pedido em 2026-12-23).

**Concluído (2026-12-23), `dev/v0.5`:** pastas e namespaces `core/` (`simitar::core`: CTD, modelagem, sampler,
`Protocol`; `Defines.h` em `simitar`), `flows/` (`simitar::flows`: engines e factory), `db/` (`simitar::db`) e
`utils/` (`simitar::utils`). Includes com a pasta (`"core/NetworkTrace.h"`). Sem mudança de comportamento: CTD do
skype e geração com seed 42 idênticas às de antes.

---

## 🚧 Em andamento / próximo imediato

#### 🟡🎬📦 Release final e arquivamento

Depois dos demais cards do épico: README atualizado, release notes no padrão `Style/ReleaseNotes.md`, versão
final com tag e um aviso de projeto encerrado (arquivado), apontando para os sucessores (OpenLiTGen e Gan-Tg).

**Limpeza (decidido em 2026-12-23):** tirar do git os binários versionados (`libsimitar.a`, `obj/`, executáveis,
`__pycache__`) e cobri-los no `.gitignore`. Só remoção da árvore atual (sem reescrever o histórico).

**Versões (decidido em 2026-12-23):** esta rodada é a v0.5; a v1 sai quando o projeto for encerrado, com o nome
*Lemur catta* (ring-tailed lemur). As anteriores usam espécies de *Eulemur*.

**Feito em `dev/v0.5` (2026-12-23):** limpeza (binários, `.metadata`, `.idea`, Eclipse, `.swp`, intermediários
LaTeX), README do `SIMITAR/` e da raiz, `ReleaseNotes.md` v0.5.0.0 (*Eulemur sanfordi*), `Docs/Releases.md`
(tabela das versões com espécie e foto, incluindo a v1 planejada) e `Docs/technical-report/TechnicalReport.md`.

**Falta:** PR de `dev/v0.5` → master e tag `v0.5.0.0` (pelo usuário); depois, a v1: aviso de projeto encerrado no
README apontando para os sucessores, e o arquivamento no GitHub.

---

## 📋 Backlog

#### ⬜🎬📉 Ajustes de cauda pesada perdem pacotes no gerador

Achado das medições do gerador libtins (2026-12-23, `TechnicalReport.md` 4.2–4.3): os ajustes de cauda pesada
escolhidos pelo AIC/BIC com parâmetro de forma < 1 perdem a maior parte dos pacotes. No `lgw10s` (seed 7):
`pareto-ml` 27% (59 fluxos), `weibull` 8,8% (10 fluxos); no teste de 4 fluxos, Pareto α = 0,19 enviou 4/367 e
Weibull forma 0,12 enviou 22/190. Pareto com α ≤ 1 tem média infinita; a Weibull de forma 0,12 tem média cerca de
dois milhões de vezes a mediana: poucos sorteios passam da janela on.

Mesma lição do OpenLiTGen: o ajuste por MLE preserva a forma, não a média.

Opções (decidir antes de implementar):
- checar a média do modelo ajustado contra a média amostral e descartar o ajuste que divergir demais (no
  trace-analyzer, antes da ordenação por AIC/BIC);
- truncar a distribuição na duração do período on (no gerador);
- manter como está (perda consciente) e só documentar.

---

## 🧊 Idea Pool

#### 🧊🎬🧮 Ajuste da Cauchy diverge (teste All fitting)

Falha pré-existente do teste de unidade "All fitting": o ajuste da Cauchy por gradiente descendente diverge nos
dados do teste (x0 = −43,6 contra 0,00575 esperado). Já falhava antes da refatoração de 2026-12 e não foi alterado.

Caminhos: ponto inicial pela mediana e meia-amplitude interquartil (estimadores robustos da Cauchy), controle de
passo (backtracking), ou trocar por MLE numérico.

---

## 🗒️ Notas e Observações

(nada ainda)
