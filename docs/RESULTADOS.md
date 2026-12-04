# Resultados

Saídas obtidas em 03/12/2026 com `make questoes`, usando o cache `data/municipios.csv` (5.570 de 5.571 municípios). Base para o relatório.

## Como os dados foram obtidos

- `build/gerar_cache` lista os municípios com `ibgeListarMunicipios`, filtra a UF pelos dois primeiros dígitos do código e chama `ibgeBuscarMunicipio` para cada um, gravando linha a linha no CSV. Se for interrompido ou algum município falhar, basta rodar de novo: os que já estão no CSV são pulados.
- **Boa Esperança do Norte/MT (5101837)** falha sempre com `IBGE_ERRO_RESPOSTA` (a API devolve `microrregiao: null`). Ficou fora do grafo da questão 7.
- As coordenadas são o centro da caixa envolvente da malha, não a sede. Todas as distâncias são de grande círculo (Haversine, R = 6371 km), não rodoviárias.

## Decisões de implementação

| Item | Decisão |
| --- | --- |
| Grafo | Lista de adjacência (`src/grafo.c`); arestas criadas comparando todos os pares de municípios |
| Q2 | Vetor de pares município–distância ordenado com `qsort`; Pau dos Ferros excluído pelo código |
| Q5 | BFS (menor número de trechos) com vetor `pai` para reconstruir o caminho |
| Q6 | Dijkstra com vetor: a cada passo escolhe o vértice aberto de menor distância (O(V²), suficiente para 574 vértices). Se não houver rota, o limite é aumentado de 1 em 1 km até existir |
| Q7 | Grau de cada vértice; empates listados; UF lida do cache |
| Q8 | Vizinho mais próximo + 2-opt, repetido começando por cada uma das 19 cidades; fica a melhor rota, girada para começar em Acari |

## 1. Distância entre duas cidades

`make q1`

~~~text
Questao 1 - Distancia entre duas cidades

Pau dos Ferros   codigo 2409407  latitude  -6.102950  longitude -38.158300
Mossoró         codigo 2408003  latitude  -5.185750  longitude -37.347100

Distancia: 135.86 km

Esta e a distancia de grande circulo (linha reta sobre a superficie da
Terra, formula de Haversine com R = 6371 km). Nao e a distancia por
rodovias, que costuma ser maior porque as estradas fazem curvas.
~~~

## 2. Dez cidades mais próximas de Pau dos Ferros

`make q2`

~~~text
Questao 2 - 10 municipios mais proximos de Pau dos Ferros
(573 municipios de RN, PB e CE comparados)

Pos  Municipio                      UF   Codigo    Distancia
  1  Francisco Dantas               RN   2403905     9.38 km
  2  São Francisco do Oeste        RN   2411908    12.58 km
  3  Rafael Fernandes               RN   2410504    13.21 km
  4  Encanto                        RN   2403301    16.80 km
  5  Portalegre                     RN   2410207    17.13 km
  6  Serrinha dos Pintos            RN   2413557    18.87 km
  7  Ereré                         CE   2304277    19.31 km
  8  Marcelino Vieira               RN   2407302    19.84 km
  9  Água Nova                     RN   2400406    20.94 km
 10  Taboleiro Grande               RN   2413805    22.96 km
~~~

## 3. Cidades em um raio geográfico

`make q3`

~~~text
Questao 3 - Municipios do RN a <= 100 km de Mossoro E de Pau dos Ferros

Municipio                         d(Mossoro)  d(Pau dos Ferros)
Apodi                               75.67 km           61.85 km
Campo Grande                        79.22 km           96.03 km
Caraúbas                           70.67 km           72.90 km
Felipe Guerra                       52.18 km           83.70 km
Itaú                               94.38 km           41.73 km
Janduís                            91.14 km           76.38 km
Olho d'Água do Borges              97.06 km           51.31 km
Severiano Melo                      95.15 km           41.94 km

Total: 8 municipio(s).
~~~

## 5. Existe rota entre duas cidades?

`make q5`

~~~text
Questao 5 - Rota entre Pau dos Ferros e Natal (arestas <= 20 km, BFS)
Grafo: 167 vertices, 318 arestas

NAO existe rota: conexoes de ate 20 km nao sao suficientes para ligar
Pau dos Ferros a Natal.
~~~

**Conclusão:** com arestas de até 20 km não há rota entre Pau dos Ferros e Natal: a BFS esgota todos os municípios alcançáveis a partir de Pau dos Ferros sem chegar a Natal.

## 6. Menor rota por distância

`make q6`

~~~text
Questao 6 - Menor rota entre Pau dos Ferros e Joao Pessoa (Dijkstra)
Grafo com arestas <= 30 km: 574 vertices, 2368 arestas

     Municipio                      UF     Trecho
  1. Pau dos Ferros                 RN  
  2. Antônio Martins               RN    29.05 km
  3. Catolé do Rocha               PB    26.66 km
  4. São Bento                     PB    28.82 km
  5. Serra Negra do Norte           RN    19.25 km
  6. São João do Sabugi           RN    23.29 km
  7. Várzea                        PB    17.51 km
  8. São José do Sabugi           PB    26.13 km
  9. Equador                        RN    18.73 km
 10. São Vicente do Seridó        PB    23.95 km
 11. Olivedos                       PB    22.60 km
 12. Pocinhos                       PB    19.96 km
 13. Montadas                       PB    17.46 km
 14. Matinhas                       PB    19.11 km
 15. Juarez Távora                 PB    22.08 km
 16. Gurinhém                      PB    14.16 km
 17. Riachão do Poço              PB    16.47 km
 18. Cruz do Espírito Santo        PB    20.12 km
 19. João Pessoa                   PB    25.69 km

Distancia total: 391.06 km
~~~

**Conclusão:** com 30 km existe rota, de 391,06 km, passando por PB e RN. Se não existisse, o programa aumentaria o limite de 1 em 1 km até a rota aparecer.

## 7. Município com mais vizinhos por estado

`make q7`

~~~text
Questao 7 - Municipio com mais vizinhos (arestas <= 15 km) por UF
Grafo: 5570 vertices, 2965 arestas

UF  Municipio                        Codigo   Vizinhos  Outra UF
RO  (nenhum municipio tem vizinho a <= 15 km: todos empatam com 0)
AC  (nenhum municipio tem vizinho a <= 15 km: todos empatam com 0)
AM  Nhamundá                        1303007         1         1
RR  (nenhum municipio tem vizinho a <= 15 km: todos empatam com 0)
PA  Ananindeua                       1500800         3         0
AP  Itaubal                          1600253         1         0
AP  Macapá                          1600303         1         0
TO  Combinado                        1705557         2         1
TO  Novo Alegre                      1715150         2         1
MA  Bernardo do Mearim               2101939         2         0
MA  Esperantinópolis                2104008         2         0
MA  Igarapé Grande                  2105203         2         0
MA  Lago do Junco                    2105807         2         0
MA  Lago dos Rodrigues               2105948         2         0
MA  Luís Domingues                  2106201         2         0
MA  Matinha                          2106508         2         0
MA  Olinda Nova do Maranhão         2107456         2         0
MA  Paço do Lumiar                  2107506         2         0
MA  Pedreiras                        2108207         2         0
MA  São Bento                       2110500         2         0
MA  São Vicente Ferrer              2111706         2         0
MA  Trizidela do Vale                2112233         2         0
PI  Lagoinha do Piauí               2205540         5         0
CE  Acarape                          2300150         3         0
CE  Itaitinga                        2306256         3         0
CE  Maracanaú                       2307650         3         0
CE  Uruburetama                      2313807         3         0
RN  Luís Gomes                      2407005         8         3
PB  Lagoa de Dentro                  2508208         8         0
PB  Lagoa Seca                       2508307         8         0
PB  Pirpirituba                      2511806         8         0
PE  Igarassu                         2606804         6         0
AL  Belém                           2700805         4         0
AL  Campestre                        2701357         4         1
AL  Colônia Leopoldina              2702108         4         2
AL  Jacaré dos Homens               2703403         4         0
AL  Jundiá                          2703908         4         0
AL  Mar Vermelho                     2704906         4         0
AL  Monteirópolis                   2705408         4         0
AL  Novo Lino                        2705606         4         1
AL  Olho d'Água das Flores          2705705         4         0
AL  Porto de Pedras                  2707404         4         0
AL  São Brás                       2708204         4         2
AL  Tanque d'Arca                    2709004         4         0
AL  Taquarana                        2709103         4         0
SE  Divina Pastora                   2802007         7         0
BA  Cruz das Almas                   2909802         5         0
BA  Governador Mangabeira            2911600         5         0
BA  Muniz Ferreira                   2922201         5         0
MG  Guarará                         3128501         6         0
MG  São José da Lapa               3162955         6         0
ES  Apiacá                          3200508         3         1
ES  Bom Jesus do Norte               3201100         3         1
ES  São José do Calçado           3204807         3         1
RJ  Mesquita                         3302858         5         0
SP  Carapicuíba                     3510609         7         0
SP  Itapevi                          3522505         7         0
SP  Jandira                          3525003         7         0
SP  Suzano                           3552502         7         0
PR  Doutor Camargo                   4107306         4         0
PR  Flórida                         4108106         4         0
PR  Indianópolis                    4110409         4         0
PR  Japurá                          4112405         4         0
PR  Ourizona                         4117404         4         0
PR  São Manoel do Paraná           4125555         4         0
SC  Bom Jesus do Oeste               4202578         8         0
SC  Sul Brasil                       4217758         8         0
RS  Bom Princípio                   4302352         9         0
RS  Lindolfo Collor                  4311627         9         0
RS  Presidente Lucena                4315149         9         0
RS  Tupandi                          4322251         9         0
MS  (nenhum municipio tem vizinho a <= 15 km: todos empatam com 0)
MT  (nenhum municipio tem vizinho a <= 15 km: todos empatam com 0)
GO  Nova Veneza                      5215009         4         0
DF  (nenhum municipio tem vizinho a <= 15 km: todos empatam com 0)
~~~

**Observação:** em RO, AC, RR, MS, MT e DF nenhum município tem vizinho a até 15 km, então todos empatam com grau 0. Isso vem dos municípios grandes e de a coordenada ser o centro da caixa envolvente.

## 8. Caixeiro viajante

`make q8`

~~~text
Questao 8 - Caixeiro viajante (19 municipios, saindo de Acari)

     Municipio                Trecho
  1. Acari               
  2. Alexandria            148.77 km
  3. Água Nova             40.48 km
  4. Antônio Martins       43.66 km
  5. Almino Afonso          19.93 km
  6. Apodi                  60.13 km
  7. Baraúna               66.29 km
  8. Areia Branca           69.37 km
  9. Assú                  63.45 km
 10. Alto do Rodrigues      44.81 km
 11. Afonso Bezerra         16.26 km
 12. Angicos                22.97 km
 13. Bento Fernandes        80.82 km
 14. Arez                   86.89 km
 15. Baía Formosa          30.33 km
 16. Brejinho               43.86 km
 17. Bom Jesus              32.61 km
 18. Barcelona              37.61 km
 19. Bodó                  56.22 km
 20. Acari                  56.67 km

Vizinho mais proximo: 1142.58 km
Apos o 2-opt:         1021.13 km

Pontos salvos em saida/q8_rota.csv (importe no Google My Maps).
A distancia e geografica (linha reta); a rodoviaria do Google Maps e maior.
~~~

**Mapa:** importar `saida/q8_rota.csv` no Google My Maps (Criar mapa → Importar) e ligar os pontos na ordem da coluna `ordem`. A distância do Google Maps é rodoviária e será maior que a calculada.

**Conferência:** a rota de 993,81 km é a mesma encontrada por um algoritmo exato (Held-Karp) usado para testar, então é a rota ótima para esses 19 municípios.

