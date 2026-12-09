# Trabalho-final-
Trabalho final da disciplina de Algoritmos e Programação


Melânia Karina Boscheto - cartão: 00600501

Sabrina Hahn Melo - cartão: 00619699

# Interface escolhida : Raylib


# Como compilar:

No windows:

// para verificar se a raylib esta instalada

Test-Path C:\raylib\w64devkit\bin\gcc.exe

$env:Path = "C:\raylib\w64devkit\bin;" + $env:Path

gcc -std=c11 -Wall -Wextra src/main.c src/mapa.c src/jogador.c src/eventos.c src/menu.c -o Jogo.exe -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm

.\Jogo.exe


# Como jogar:

Ao abrir, o jogo mostra o menu com os mapas que estão na pasta mapas.

*Menu:* setas escolhem o mapa, Enter joga, Q sai

*Partida:* setas ou WASD andam, Q desiste

*Tela final:* R volta ao menu de mapas, Q sai

Como adicionar um mapa:

Coloque um arquivo .txt dentro da pasta mapas (o nome pode ser qualquer um). Ele aparece no menu na próxima vez que o menu abrir, ou ao apertar R no menu. Se o mapa tiver erro, o jogo avisa no menu e o motivo aparece no terminal.

Formato do arquivo:

8 16        linhas e colunas do mapa

35 3        energia inicial e mínimo de cristais

################

#P..#...C...#..#

... (uma linha de texto para cada linha do mapa)

## Tamanho mínimo de terminal ou janela
 
- **Terminal:** não há tamanho mínimo. Ele só mostra as mensagens de erro quando um mapa é inválido.
- **Menu:** janela fixa de 900 x 600 pixels.
- **Partida:** a janela se ajusta ao mapa e mede "colunas x 64 + 240" de largura por "linhas x 64" de altura
  (64 pixels por casa e 240 pixels de painel lateral).

## Limitações conhecidas
- Os textos não têm acento, porque a fonte padrão do Raylib não os desenha.
- Não há nem salvamento de progresso, nem recorde.
- O programa precisa ser executado da pasta raiz, onde está a pasta "mapas".
  

## Divisão de responsabilidades

| Arquivo | Atividade | Responsável/Responsáveis |
| --- | --- | --- |
| main.c | Cria a janela e repete menu, partida e tela final | Melania |
| menu.c | Lista os ".tSxt" da pasta "mapas", ordena e carrega o mapa escolhido | Melania |
| mapa.c | Lê e valida o arquivo, desenha o mapa, o personagem, a animação e o painel | Melania e Sabrina |
| jogador.c | Lê o teclado, move o personagem e controla o tempo e os estados da partida | Melania |
| eventos.c | Aplica o efeito de cada casa, decide vitória e derrota e desenha a tela final | Sabrina |
| jogo.h | Tipos, constantes e protótipos compartilhados | Melania e Sabrina |
 
## Extensões
 
- menu que lista qualquer mapa `.txt` colocado na pasta "mapas"
- personagem desenhado com formas do Raylib, com animação ao coletar cristal (corpo estica, boca abre e aparece "+1")
- cronômetro no formato mm:ss, no painel e na tela final
- mensagens de feedback na tela para cada ação

## Eventos

O jogo possui três eventos que podem ser encontrados durante a exploração do mapa:

- **Recuperação (R)**: aumenta a energia do jogador em 3 unidades.

- **Armadilha (A)**: reduz a energia do jogador em 3 unidades. Caso a energia fique negativa, seu valor é ajustado para zero.

- **Evento Extra (E)**: quando disponível*, movimenta automaticamente o jogador uma casa na diagonal, para baixo e para a direita. A movimentação ocorre somente se a posição de destino estiver dentro dos limites do mapa e não for um obstáculo.

Além dos eventos, existem **Cristais (C)**, que são coletados quando o jogador passa pela casa.

Todos os eventos são desativados após sua utilização (a casa é transformada em caminho livre ".").

*Disponibilidade do evento E: o evento extra fica disponível após 30 segundos do início da partida. Caso o jogador entre na casa E antes desse período, o evento não será ativado e a casa permanecerá disponível para uma tentativa posterior. Após os 30 segundos, ao entrar novamente na casa, o jogador será deslocado automaticamente uma posição para baixo e uma para a direita, desde que a posição de destino seja válida. Caso exista um obstáculo ou a posição esteja fora dos limites do mapa, o deslocamento não será realizado. O evento será consumido mesmo quando o deslocamento estiver bloqueado.

## Testes realizados

Foram realizados testes para verificar as principais funcionalidades do jogo, incluindo movimentação, eventos, condições de encerramento e validação de movimentos.

| **Teste** | **Comportamento** | **Resultado** |
| --- | --- | --- |
| Carregamento do mapa | Mapa do arquivo aparece corretamente na tela | Aprovado |
| Arquivo ausente| Mensagem clara; programa encerra sem travar; terminal normal | Aprovado |
| Arquivo malformado | Mensagem clara; programa encerra sem travar | Aprovado |
| Tela pequena (ncurses) | Mensagem clara com o tamanho necessário; programa encerra sem travar | Aprovado |
| Limite | Posição, energia e turnos não mudam; mensagem aparece | Aprovado |
| Coleta | Posição, energia e turnos não mudam; mensagem aparece | Aprovado |
| Evento positivo | Cristais aumentam; casa vira . | Aprovado |
| Evento negativo | Energia aumenta conforme a regra documentada; mensagem aparece | Aprovado |
| Evento consumido | Nenhum efeito novo | Aprovado |
| Saída sem requisito | Partida continua; mínimo de cristais é informado | Aprovado |
| Vitória | Tela de fim mostra vitória | Aprovado |
| Derrota | Tela de fim mostra derrota | Aprovado |
| Desistência | Tela de fim mostra desistência | Aprovado |
| Jogar novamente | Nova partida com mapa, energia, cristais, turnos e posição reiniciados | Aprovado |
| Sair | Programa encerra; terminal ou janela fecha normalmente | Aprovado |

Os resultados foram registrados após a execução dos testes nos mapas disponibilizados e foram todos aprovados.


## Caminhos para a vitoria

Em ambos os mapas a energia inicial é 35 e o mínimo é 3 cristais. As linhas e colunas abaixo são contadas a
partir de 1, dentro do desenho do mapa. As setas são as teclas de direção, e "1xbaixo" quer dizer um
movimentos para baixo.
 
**mapa1.txt** (29 movimentos, energia final **6**, 3 cristais):
 
    2xbaixo 2xdireita 1xbaixo 1xdireita 2xbaixo 1xesquerda 1xdireita 3xcima 3xdireita 1xcima 1xdireita 3xbaixo 2xdireita 1xbaixo 4xdireita 1xcima
 
Coleta os cristais das posições (linha 7, coluna 4), (linha 4, coluna 5) e (linha 3, coluna 9) e termina na
saída.
 
**mapa2.txt** (21 movimentos, energia final **14**, 3 cristais):
 
    4xbaixo 6xdireita 1xbaixo 2xdireita 1xcima 2xdireita 1xbaixo 3xdireita 1xcima
 
Coleta os cristais das posições (linha 6, coluna 2), (linha 6, coluna 12) e (linha 7, coluna 14) e termina na
saída. 
