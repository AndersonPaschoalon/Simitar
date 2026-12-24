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

#### ✅🎬📉 Ajustes de cauda pesada perdem pacotes no gerador

Achado das medições do gerador libtins (2026-12-23, `TechnicalReport.md` 4.2–4.3): os ajustes de cauda pesada
escolhidos pelo AIC/BIC com parâmetro de forma < 1 perdem a maior parte dos pacotes. No `lgw10s` (seed 7):
`pareto-ml` 27% (59 fluxos), `weibull` 8,8% (10 fluxos); no teste de 4 fluxos, Pareto α = 0,19 enviou 4/367 e
Weibull forma 0,12 enviou 22/190.

**Decisão (2026-12-23):** descartar ou truncar o que o AIC/BIC escolheu contraria a filosofia do SIMITAR; não fazer.
A limitação vira um trade-off explícito, escolhido por quem gera o tráfego.

**Concluído (2026-12-23), `dev/v0.5`:** `simitar-gen -c/--flow-termination-criteria timeout|packet-count`
(padrão `timeout`, o comportamento anterior). Medido com seed 42 nos 4 fluxos:
- `timeout`: 794/802, 498/500, 4/367, 22/190 (igual a antes);
- `packet-count`: exponencial e normal enviam tudo (802/802, 500/500); Pareto α = 0,19 e Weibull 0,12 não terminam
  em 5 min (um sorteio da cauda pode durar horas): o Pareto parou após 6 pacotes, o Weibull mandou 52 em 70 s.
A regra intermediária ficou em um card próprio ("Critério de término intermediário").

**Revisão (2026-12-23):** boa parte dessa perda era artefato de um defeito. As 4 regressões pareavam as amostras em
ordem temporal com a CDF ordenada (card "Novos candidatos"); as Weibull de forma ~0,1, inclusive a 0,12 do teste de
4 fluxos, vinham daí. Com as amostras ordenadas, o `lgw10s` vai de 82,9% para 92,0% dos pacotes; com os candidatos
novos, para 95,1% (96,5% com `compromise` k = 2). O que sobra está em `pareto-ml` e `weibull-wls`.

#### ✅🎬🧮 Ajuste da Cauchy diverge (teste All fitting)

Falha do teste de unidade "All fitting": o ajuste da Cauchy por gradiente descendente diverge nos dados do teste
(x0 = −43,6 contra 0,00575 esperado).

**Causa e correção (2026-12-23), `dev/v0.5`:** não era o método, era um bug de digitação. Em `DataProcessor.h`,
`double almost_zero = 000001;` é um literal **octal** igual a 1 (não 1e-6). A Cauchy limita a CDF empírica a
[almost_zero, almost_one] antes de `tan(π(F − 1/2))`; com almost_zero = 1, toda a CDF virava 1 e todo y virava
tan(π/2) ≈ 1,6e16. Corrigido para `0.000001`: "All fitting" passa com os parâmetros esperados.
- O bug existe desde 2017 (`7f59e89`), só no C++. A dissertação (cap. 4) descreve o piso de 1e-6 e suas tabelas vêm
  do protótipo em Octave, então os resultados dela não são afetados. A frase da dissertação de que a Cauchy ajusta
  mal "por causa da divergência rápida da tangente" vale para o C++ por causa deste bug.
- Os defaults do C++ (γ = 1,94, x0 = −7,25) são o resultado do Octave para o bigFlows.
- No skype, nenhum fluxo mudou de modelo selecionado; a Cauchy subiu de 7ª para 6ª em 1 fluxo.

Os desdobramentos (regressão linear uniforme, novo modelo robusto) estão em cards próprios.

#### ✅🎬⚖️ Critério de término intermediário (80% pacotes / 80% tempo)

Ideia do usuário (2026-12-23): regra intermediária entre `timeout` e `packet-count` (ex.: 80% dos pacotes / 80% do
tempo).

**Reformulação aprovada (2026-12-23):** a regra 80/80 não cobria o caso que importa (janela estourada com < 80% dos
pacotes). O que fica entre os dois modos é um **limite k de extensão da janela**: o período pode durar até k vezes o
tempo on capturado; termina ao enviar os pacotes capturados ou quando o próximo pacote cairia além do limite.
`timeout` = k 1, `packet-count` = k ∞, `compromise` = k finito.

**Concluído (2026-12-23), `dev/v0.5`:** `-c compromise` e `-k/--max-window-extension` (padrão 2). Uma regra só no
`TinsFlow`. Resultados (seed 42 / `lgw10s` seed 7): `timeout` idêntico ao anterior (83,3%); `compromise` k = 2 dá
83,8% (leves 100%; `pareto-ml` 27,0 → 28,2%, `weibull` 8,8 → 12,7%): o k fecha as perdas de borda dos modelos leves,
mas não segura um sorteio de horas das caudas pesadas. Escolher k exige uma métrica (card do Hurst).

#### ✅🎬📐 Regressão linear uniforme (desacoplar do modelo)

Desacoplar a regressão linear dos modelos (pergunta do usuário, 2026-12-23).

**Decisão (2026-12-23):** a implementação específica (gradiente descendente) nunca foi parte da contribuição;
todos os 4 modelos por LR são uma reta depois de linearizados, então mínimos quadrados cobrem todos. Defaults: valores
quaisquer que façam sentido; eles competem no AIC/BIC. Não regenerar os XML já existentes.

**Concluído (2026-12-23), `dev/v0.5`:**
- `linearRegression()` em forma fechada (sem passo, sem iterações, sem divergência; reporta reta indefinida) e
  `linearizedFitting(LinearizedModel, ...)`; cada modelo é só {família, h, g, g', θ → parâmetros, defaults}.
  Gradiente, função de custo e feature matrix removidos.
- Valores esperados do "All fitting" atualizados para as retas exatas, conferidos com `numpy.polyfit` (10 dígitos).
- Análise do `lgw10s` em 204 s (era 330 s).
- **Achado:** a reta de mínimos quadrados não é o ótimo da verossimilhança. Com as amostras ordenadas, o gradiente
  parado cedo dá AIC melhor em 224 de 431 comparações (Pareto: 96 de 108), uma regularização involuntária. Os números
  anteriores (137 × 87, seleção mudando em 1 de 108) foram medidos com o defeito de ordenação e foram descartados.
  A correção veio nos mínimos quadrados ponderados (card "Novos candidatos").

#### ✅🎬📐 Novos candidatos: mínimos quadrados ponderados, lognormal e gama

Ideia do usuário (2026-12-23), a partir da "regularização involuntária" do gradiente: regularizar? Proposta aceita:
não uma regularização com hiperparâmetro (ridge puxa para zero, o que não significa nada numa reta linearizada), mas
corrigir a causa, com técnicas padrão da análise de Weibull, sem hiperparâmetro. E, já que o custo do gradiente saiu,
acrescentar modelos recorrentes na literatura: lognormal (usado pelo OpenLiTGen) e gama. Chi-quadrado não: é a gama
com escala fixa em 2, e o ajuste dependeria da unidade de tempo.

**Concluído (2026-12-23), `dev/v0.5`:**
- **Defeito encontrado:** desde 2017 o C++ passava as amostras em ordem temporal para as 4 regressões, enquanto a CDF
  empírica é ordenada (o protótipo em Octave ordenava; os testes também, por isso não pegaram). Corrigido.
- **Mínimos quadrados ponderados** como candidatos novos (`weibull-wls`, `exponential-wls`, `pareto-wls`,
  `cauchy-wls`): posições de Bernard (i − 0,3)/(n + 0,4) e pesos 1/(g'(F)² F(1 − F)) (método delta).
- **`lognormal`** e **`gamma`** por máxima verossimilhança (gama: chute de Minka + Newton; digama/trigama
  implementadas).
- Teste unitário novo: os 6 ajustes batem com `numpy.polyfit` ponderado e `scipy.stats` (10⁻⁶ relativo). 33/33.
- **Refatoração pedida pelo usuário (cadeias de if):** `core/StochasticModels.h`, com `DistributionFamily`
  (Strategy: densidade + sorteio) e um registro de uma linha por modelo, usados por `StochasticModelFit`,
  `StochasticSampler`, `logLikehood` e `DitgFlow` (tabela de opções). Os sorteios com a mesma seed são idênticos
  bit a bit (26000 sorteios de 13 modelos).
- **Resultados no `lgw10s`:** `cauchy-wls` vence `cauchy` em 108/108 fluxos, `pareto-wls` vence `pareto-lr` em
  103, `lognormal` vence `pareto-ml` em 97. Seleção: lognormal 46, cauchy-wls 31, gamma 11, pareto-ml 10, weibull 5,
  weibull-wls 4, normal 1. Pacotes enviados (seed 7): 82,9% (antes) → 92,0% (ordenação) → 95,1% (candidatos novos)
  → 96,5% (`compromise` k = 2). Análise: 222 s.
- Relatório técnico (3.3, 3.4, 4.3) e release notes atualizados.

#### ✅🎬🧹 Estilo do código: headers/fontes, privados, this->, Doxygen

Pedido do usuário (2026-12-23): estilo uniforme em todo o código C++.

Feito em seis commits na `dev/v0.5`, cada um verificado com os mesmos 33 testes, os descritores de todos os traces
idênticos byte a byte e 26000 sorteios idênticos:
- `simitar::statistics` (modelos, famílias, `ModelFitter` extraído do `DataProcessor`, sampler); `utils/ListUtils.h`.
- Toda classe com lógica separada em header e fonte; nenhuma classe só no `.cpp` (famílias de distribuição,
  `NetworkFlowFactory::Engine`, `DitgFlow::DitgIdtOption` foram para headers).
- Membros privados a menos que outra classe precise: 53 viraram privados (o compilador decidiu, em 3 rodadas).
- `this->` em todo acesso a membro (738 inserções, via libclang).
- Doxygen em todas as 455 declarações públicas, `//` nos 147 métodos privados (4 agentes, só comentários).

Achados dos agentes na documentação, não corrigidos: `ModelFitter::logLikehood` devolve +inf para família
desconhecida (deveria ser -inf); `StochasticModelFit::print` imprime param1 duas vezes; métodos declarados e nunca
definidos em `NetworkTrace`, `RegressionTests` e `cfunctions.h`; fórmulas da Weibull e da normal sem o sinal no
comentário de `StochasticModelFit.h`.

#### ✅🎬🐛 Corrigir os engines Iperf e D-ITG

Pedido do usuário (2026-12-23): revisar e corrigir os engines Iperf e D-ITG antes do PR.

Argumentos do ITGSend 2.8.1 medidos com ITGDec (Tabela 3.3 do relatório): distribuições em ms; `-W` recebe escala
antes da forma (contrário ao help); `-C` e `-E` em pacotes/s; `-s` semente em (0, 1).

D-ITG: `-t` = período ON × k (era a duração do fluxo ×1000), `-z` pacotes do período, Weibull na ordem certa, `-C`
como taxa, opções por família (gamma e exponencial novas), laço limitado (UB em fluxo de 1 pacote), `-c` = payload
médio do período, semente vinda do `--seed`, servidor reinicia o `ITGRecv` quando ele aborta. arboc3: 17 → 26–28 de
36 pacotes; http-chunked-gzip: 26/28 (timeout) e 28/28 (packet-count).

Iperf: `--num` em bytes, sem `--bind`/`--ttl`/`--nodelay` duplicado, pps só em UDP com `--len`, TCP em bits/s,
`timeout(1)` para o k do compromise. Só compilado: o Iperf não está instalado no host; fica para o teste em Docker.

#### ✅🎬🐳 Teste da instalação do zero em Docker

Teste da instalação do zero num container Ubuntu 24.04, seguindo os Steps 1–6 do README. Os arquivos ficam em `SIMITAR/tests/docker/`:
- `Dockerfile`: clona o branch do GitHub;
- `engines-check.sh`: roda o analyzer, os 3 engines nos 3 critérios com 2 descritores, e o round trip pelo sniffer.

Resultado: build sem warnings, 4 engines, 33 testes ok. O teste achou e corrigiu 4 defeitos que o host escondia:
- **Sniffer:** o uv escolhia Python 3.15, e o PyShark 0.6 não lê nada a partir do 3.14. O projeto agora exige `requires-python <3.14`.
- **Sniffer:** engolia erros e saía com status 0, e deixava trace vazio no banco, que derruba o analyzer.
- **Iperf 2.1.9:** recusava o TCP por causa do `--len` padrão de 128 KB, e não manda dados com escrita < 92 B. Agora `--len` = payload médio, no mínimo 92.
- **libtins:** abortava com IP vazio (descritor arboc de 2017). Agora usa o endereço não especificado, com warning.

Commits 2567f6f..227aa46 (dev/v0.5).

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

---

## 🧊 Idea Pool

#### 🧊🎬🧪 Novo modelo: Cauchy por estimadores robustos

Ideia (2026-12-23): um **novo** modelo estocástico, a Cauchy estimada por estimadores robustos: x0 = mediana e
γ = metade da amplitude interquartil (Q3 − Q1)/2. Entra como mais um candidato (ex. `cauchy-rb`), ao lado da
`cauchy` por regressão linear, e o AIC/BIC decide, como já acontece com `exponential-me`/`exponential-lr` e
`pareto-ml`/`pareto-lr`.

Custo: uma função de ajuste, o nome no `StochasticModelFit`, o sorteio no `StochasticSampler` (mesma família) e o
rótulo no XML (v1 e v2). Sem impacto nos modelos existentes.

#### 🧊🎬🎯 Hurst como calibrador dos hiperparâmetros (realimentação)

Ideia do usuário (2026-12-23): usar o expoente de Hurst como calibrador geral dos hiperparâmetros do gerador, por
realimentação: ajustar em tempo real parâmetros como o k de `--max-window-extension` (ou o critério de término) para
que o Hurst do tráfego sintético se aproxime do Hurst do trace original.

Contexto: no mestrado o Hurst entrou só na validação (cap. 4 e 5 da dissertação), sem um encaixe natural no gerador.
Hoje, k e o critério de término são escolhidos sem métrica nenhuma (`TechnicalReport.md`, seção 5 e Apêndice B).

Pontos em aberto: estimador de Hurst online (janelas deslizantes, wavelets como no OpenLiTGen), qual agregado medir
(bytes ou pacotes por intervalo, no trace inteiro ou por fluxo), a malha de controle (que parâmetro mexer, com que
passo) e o custo dentro do gerador. Isso extrapola a ideia original do SIMITAR; avaliar se cabe aqui ou num sucessor.

**Destino (usuário, 2026-12-23): o DeepTG, sucessor do SIMITAR.** O DeepTG deve reunir, lado a lado, GANs, LLMs,
ARIMA (clássico), cadeias de Markov (sem ML), forecasting do estado da arte e a realimentação pelo expoente de Hurst.
O modelo deve ficar conceitualmente simples e crescer **na horizontal** (mais modelos concorrendo, como o AIC/BIC
faz no SIMITAR), não em profundidade (nada de dezenas de camadas, como no LiTGen). A maior complexidade que o
usuário quer acrescentar é justamente esta: o **ajuste automático dos hiperparâmetros por realimentação**, e a malha
de controle pode ficar mais elaborada. Em aberto: manter a base de código do SIMITAR ou começar do zero. As demais
ideias do usuário estão registradas em `Temp/`.

#### 🧊🎬📐 Novo modelo de tamanho de pacote: pdf bimodal de Castro et al.

Ideia do usuário (2026-12-23): incluir um modelo de tamanho de pacote da literatura, citado na dissertação, além dos
ajustes atuais. Hoje cada fluxo separa os tamanhos em dois modos (≤ 500 bytes e > 500) e ajusta, em cada modo,
`constant` (média), `normal` (momentos) e `exponential-me`, ordenados por AIC/BIC (`ModelFitter::fitModelsPsSize`).
Não há uso da moda.

**Referências (dissertação, cap. 2 e 3.4; PDFs em `Docs/References/PacketSize/`):**
- Castro, Kumar, Alencar, Fonseca, *A packet distribution traffic model for computer networks*, ITS 2010
  (`packet-distribution-model`): **o modelo**. Uma pdf bimodal de um parâmetro, no tamanho normalizado pela MTU
  (w ∈ (0, u)):
  p(w) = exp(−[arccos((2w − u)/u)]² / (2σ²)) / (2σ √(2π) √(u² − (2w − u)²)), σ > 1, ajustado por mínimos quadrados ao
  histograma. σ ≈ 2,7–4,3 em LAN/torrent/FTP e 10–36 em traces de Internet por protocolo. Baixado.
- Castro, Alencar, Fonseca, *Probability density functions of the packet length for computer networks with bimodal
  traffic*, IJCNC 5(3), 2013, doi:10.5121/ijcnc.2013.5302: versão de periódico; propõe pdf baseada em normal ou
  beta conforme o tráfego. **Não baixado** (o CORE bloqueia download automático):
  https://core.ac.uk/download/357296816.pdf
- Castro, tese de doutorado (UFCG, 2011): o mesmo modelo, com pdf e CDF. Baixado.
- Ostrowsky, da Fonseca, Melo, *A traffic model for UDP flows*, ICC 2007 (`udp-flows-model`): modos em 120 e 1350
  bytes, corte em 750 bytes. O PDF do ICC não é público; baixada a versão de periódico, *A multiscaling traffic model
  for UDP streams* (SIMPAT, 2012), da página do prof. Nelson da Fonseca.
- Varet, Larrieu, *Realistic network traffic profile generation: theory and practice*, CIS 7(2), 2014
  (`sourcesonoff-paper`). **Não baixado** (o HAL bloqueia download automático): https://hal.science/hal-00955420

**Observações para a implementação:**
- Com θ = arccos((2w − u)/u), a pdf de Castro corresponde a θ normal com desvio σ, truncado em [0, π]: o sorteio seria
  w = u(1 + cos θ)/2, e o ajuste poderia ser por máxima verossimilhança em vez de mínimos quadrados no histograma.
  Hipótese a conferir na tese.
- O modelo descreve os dois modos de uma vez; entraria como candidato ao lado do par de modos atual, competindo no
  AIC/BIC. Isso exige comparar verossimilhanças da mistura de dois modos com as de um modelo único.
- Divergência a decidir: a dissertação (3.4) define o corte dos modos em **750 bytes** (como Ostrowsky et al.), mas o
  código usa **500**.

---

## 🗒️ Notas e Observações

(nada ainda)
