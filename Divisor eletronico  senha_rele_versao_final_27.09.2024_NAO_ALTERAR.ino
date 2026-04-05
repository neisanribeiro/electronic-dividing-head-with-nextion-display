/* Programa de controle de mesa rotativa do Arduino

   ************************************************** ************
     AVISO! ESTA É UMA VERSÃO BETA DO PROGRAMA 
     APENAS PARA FINS DE TESTE E DEPURAÇÃO.
   ************************************************** ************

   Teclado matricial 4x4 e LCD 20 x 4.
   Driver A4988 Stepstick/Pololu

   Inspirado por esboços escritos por bmac2 e tjwal;
   Veja aqui: http://www.homemodelenginemachinist.com/showthread.php?t=26744

   Novo esboço escrito por K. Quiggle 2019
   Tradução italiana por EBGmodels 2022
   Tradução Portugues do Brasil por Nei Ribeiro 2026
   
       Este esboço melhora o original das seguintes maneiras:

       - o movimento é implementado com aceleração e desaceleração
       - a precisão do movimento é melhorada calculando movimentos usando variáveis flutuantes antes de converter para etapas int,
         para evitar erros cumulativos de arredondamento
       - uma opção está incluída para rotação contínua com configurações de velocidade variáveis
       - uma opção está incluída para movimentos de arco (rotação dentro de um ângulo fixo)

   AVISO! : esta pode não ser a versão mais recente deste programa e pode conter erros não corrigidos.
             Veja o link abaixo para mais informações e links para versões mais recentes (se houver):

             https://sites.google.com/site/lagadoacademy/miscellaneous-projects/stepper-motor---accelstepper-h


             Veja este link para detalhes de hardware:

             https://sites.google.com/site/lagadoacademy/machining---lathes-mills-etc/build---electronic-indexing-head



   OBSERVAÇÕES SOBRE O PRIMEIRO USO:

   1. Pode ser necessário alterar o endereço na linha que começa com "LiquidCrystal_I2C lcd(0x3F,20,4)" para corresponder ao endereço do monitor.
     Se 0x3F não funcionar, tente 0x27 e vice-versa.

   2. Na primeira vez que usar o esboço, use a opção Configurações para inserir as configurações apropriadas para o seu indexador.
      As configurações são armazenadas na memória permanente, portanto, você só precisa fazer isso uma vez, a menos que altere seu hardware ou
      decidir alterar uma configuração.

   3. Você DEVE definir a correção de folga para 0 (sem correção) ou para o valor correto para seu hardware. Qualquer outro
      configuração dará resultados erráticos ao mudar a direção de rotação.

   4. No primeiro uso, você deve girar uma rotação completa na direção em que planeja usar sua mesa rotativa, para remover
      qualquer folga inicial no sistema e para estabelecer o sentido de rotação inicial.

   5. As direções de rotação são no sentido horário e anti-horário - elas são indicadas no visor. Se a rotação da sua mesa
      não corresponder ao display, inverta os valores dessas duas variáveis no programa.

   Instruções:

   Este programa permite a operação de uma mesa rotativa em quatro modos:

   Modo 1: Modo de índice: Mova a tabela em etapas indexadas
           - o tamanho do passo pode ser definido em graus ou número de lados (ou dentes da engrenagem)

   Modo 2: Modo Jog: Mova a mesa em passos de jog; ou seja, mova o motor de passo em incrementos de 1, 10 ou 100 passos.
           Este modo é usado para definir a posição do movimento do arco e para ajudar a determinar a correção da folga.

   Modo 3: Modo arco: Mova a mesa em um arco definido, com movimento para frente e para trás entre as posições definidas.

   Modo 4: Modo Contínuo: Mova a mesa continuamente até parar.

   O programa também permite a compensação de folga. A quantidade de folga deve primeiro ser determinada experimentalmente (ver
   instruções); isso pode ser inserido nas configurações do programa. A correção de folga pode ser ativada ou desativada
   como desejado. Quando a correção de folga está ativada, um símbolo ← de seta para trás é mostrado nas exibições relevantes.

   Inicialização do programa:

      Quando o programa é iniciado pela primeira vez, o número da versão do programa é exibido, juntamente com uma opção para "Rotação inicial"
      no sentido horário (CW) ou anti-horário (CCW).
     
                         MENU DE INICIAÇÃO
                     +--------------------+
                     |Controle de Mesa Rotativa|
                     |V2-Rev.4.67 2019 |
                     |Rotação inicial? |
                     |#=SAIR A=CW B=CCW|
                     +--------------------+

              Observação: SE VOCÊ ESTIVER USANDO O PROGRAMA (OU UMA ATUALIZAÇÃO) PELA PRIMEIRA VEZ, use a tecla #=SAIR
              para mover para o Menu Principal e selecione D=Configurações para inserir seus dados. Você também pode usar a tecla #=EXIT para
              apenas pule esta etapa.

      Se você inseriu anteriormente as configurações do programa para seu motor de passo e mesa rotativa, ainda é aconselhável
      realizar uma rotação inicial por dois motivos:

        1. Remova qualquer folga do seu sistema para estabelecer uma posição inicial bem definida
        2. Fornecer ao programa uma "direção do último movimento" definida (clockDir no programa); o
           programa precisa dessas informações para fazer movimentos precisos. Caso contrário, a configuração padrão é
           clockDir = CW

   MENU PRINCIPAL:

      O menu principal fica assim:
         +--------------------+
         |1: Graus 3: Lados|
         |4: Jog 6: Arco |
         |7: Contínuo
       |9: Configurações |
         +--------------------+

      Os números de seleção são escolhidos de forma que a posição do teclado e a posição do display correspondam aproximadamente.

      As opções de teclado acima selecionam o seguinte:

      1: Insira o número desejado de graus por movimento. Mova a mesa rotativa o número especificado de graus
         com cada movimento, na direção CW ou CCW.

      3: Insira o número desejado de lados do polígono ou dentes da engrenagem; a partir disso, o número necessário de graus por
         movimento será calculado. Mova a mesa rotativa o número calculado de graus com cada movimento,
         na direção CW ou CCW.

      4: Mova a mesa rotativa por etapas do motor em incrementos de 1, 10 ou 100 etapas para frente ou para trás
         direção. Isso permite mover a mesa rotativa para uma posição específica.

      6: Mover a mesa rotativa para frente e para trás em um arco, começando na posição atual e terminando em um segundo
         posição CW a partir da posição inicial. Um submenu desta escolha permite definir a segunda posição
         especificando um número de graus ou por movimentos de jog.

      7: Mova a mesa rotativa continuamente na direção CW ou CCW. Um submenu para esta escolha permite
         definindo a velocidade e aceleração do motor para esta escolha.

      9: Esta opção entra no modo de configuração, que permite inserir (e armazenar em memória permanente) o
         configurações do programa explicadas abaixo.


   CONFIGURAÇÕES DO PROGRAMA:

      Na primeira vez que você usa o programa, as configurações necessárias para seu motor de passo e mesa rotativa são indefinidas.
      A opção 9=Configurações permite inserir as configurações iniciais do seu sistema ou alterar as configurações conforme
      necessário. Todas as configurações inseridas serão armazenadas na memória permanente, portanto, você não precisará inseri-las novamente se desligar
      fora do programa. Você pode alterar as configurações iniciais a qualquer momento usando a opção Configurações novamente. Os valores
      armazenados por esta opção são os seguintes:

      1. O número total de etapas completas em uma rotação completa do motor de passo (normalmente 200, mas outros valores são possíveis)
      2. O número de microetapas por etapa completa (conforme definido no hardware do controlador do motor de passo)
      3. A relação de engrenagens da mesa rotativa
      5. Configuração de folga - On (use a compensação de folga) ou Off (não compense a folga)
      6. Compensação de folga: O número total de microetapas de folga no sistema (consulte CORREÇÃO DE RETORNO abaixo).
          Nota: Se a compensação de folga estiver desativada, você não será solicitado a fornecer um valor de compensação de folga
      7. Configuração de início do bipe - Ligado ou Desligado; isto é para um bipe de hardware opcional (veja os comentários abaixo). Se um bipe for usado
         e estiver ativado, o controlador emitirá um bipe no início de um movimento.
      8. Configuração de parada do bipe - Ligado ou Desligado; isto é para um bipe de hardware opcional (veja os comentários abaixo). Se um bipe for usado
         e estiver ativado, o controlador emitirá um bipe ao concluir um movimento ou para alertar sobre a necessidade de entrada no teclado.
      9. Configuração de velocidade máxima para o motor de passo. Isso será diferente para cada motor de passo e mesa rotativa
         combinação. Consulte VELOCIDADE MÁXIMA e ACELERAÇÃO abaixo.
      10. Aceleração - a rapidez com que o motor acelera até a velocidade máxima e desacelera até parar. Ver
         VELOCIDADE MÁXIMA e ACELERAÇÃO abaixo.
     10. Porcentagem de velocidade máxima - esta configuração permite que o motor de passo seja executado em alguma porcentagem da velocidade máxima
         velocidade máxima. A porcentagem pode ser menor que 100% ou maior que 100%. Isso é usado para selecionar rapidamente
         diferentes velocidades do motor ao girar continuamente.
     11. Modo de parada - o método para parar a rotação contínua. Isso é explicado com mais detalhes em Contínuo
         Modo abaixo.
        

   VELOCIDADE MÁXIMA e ACELERAÇÃO:

      Se você estiver usando este programa pela primeira vez, ou tiver feito alterações de hardware ou alterado o micro-passo
      valor, você deve definir a velocidade máxima do motor e a aceleração primeiro. A maneira mais fácil de determinar rapidamente
      bons valores de velocidade e aceleração é usar o Modo Contínuo, que tem a opção de configurar esses valores
      (veja mais sobre este modo abaixo).
     
      A velocidade máxima do motor deve ser ajustada para um valor "conservador" que evitará travamento ou salto. O
      o valor máximo possível encontrado através do experimento é 4000 (passos/seg), mas sua configuração real será muito
      menos que isso. Meu indexador usa os valores abaixo, mas seus valores provavelmente serão muito diferentes.

      Da mesma forma, defina a aceleração para um valor que não fará com que seu sistema "perda de posição". Uma vez que este programa
      não recebe feedback sobre a posição física real da mesa rotativa, assume que a mesa se move um passo
      para cada sinal de passo dado; se por algum motivo a mesa não avançar quando um sinal de passo é dado, então
      a mesa e o programa estarão fora de sincronia e os movimentos da mesa não serão mais contabilizados
          urate.

            Micro-Max
            velocidade de passo aceleração
            -------- ----- ------------
                1 850 200
                2 2500 1000

      A única maneira de determinar os melhores valores para velocidade e aceleração é por tentativa e erro. Comece com valores baixos
      que funcionem bem e, em seguida, aumente os valores até que o motor comece a travar, hesitar ou pular. Em seguida, defina o
      valores para uso real para números 10% ou 20% abaixo dos valores de parada para permitir uma margem de segurança. Porque massa
      a inércia é um grande fator nessas configurações, as execuções de teste devem ser feitas com a mesa rotativa MAIS um típico
      peça de trabalho para que a "carga de trabalho" da mesa seja levada em consideração.

             De acordo com a documentação do AccelStepper: "O motor mais rápido
             a velocidade que pode ser suportada de forma confiável é de cerca de 4000 passos por segundo
             a uma frequência de clock de 16 MHz no Arduino, como Uno, etc."

   CORREÇÃO DE RETROCESSO:

      O procedimento para determinar a correção da folga é o seguinte:

      1. Usando Configurações, desative a correção de folga
      2. Coloque o Arduino no Modo Grau e defina para 360 graus.
      3. Avance o motor no sentido anti-horário uma volta completa.
      4. Marque a posição existente da mesa rotativa. Uma boa maneira de fazer isso é montar um apontador laser no
         mesa rotativa e aponte o ponto do laser para uma superfície próxima; marque a posição do ponto do laser no
         posição existente (um ponto preto em uma nota adesiva funciona bem para isso).
      5. Mova uma volta completa na direção oposta (CW). Você verá que o ponto do laser não voltou para o
         posição marcada - este é o erro de folga.
      5. Saia e mude para JogMode. Usando o modo Jog, gire a mesa na direção CW até que o ponto retorne ao
         posição original. O número total de etapas mostrado é a quantidade de compensação de folga necessária.
      6. Repita o procedimento várias vezes para verificar se a compensação de folga é precisa e repetível.
      7. Use a opção Configurações para salvar o valor de compensação de folga.

   Observação sobre as configurações: depois de definir a velocidade máxima, aceleração e compensação de folga, recomendo testar novamente
   seus valores escolhidos girando o indexador para frente e para trás em 360 graus usando o método do ponteiro laser para marcar
   posição. Se você achar que o ponteiro está um pouco errado, você pode estar perdendo etapas. Tente reduzir o
   velocidade ou aceleração para ver se isso corrige o problema. Alternativamente, você pode ajustar a folga por
   um passo ou dois.


   MODOS DO PROGRAMA: Este programa permite o movimento da mesa rotativa em vários modos diferentes.
   -------------------------------------------------- -----------------------------------

   MODO DE ÍNDICE: Graus ou Lados)

      Este modo move a mesa rotativa em um incremento predefinido a cada movimento, na direção CW ou CCW.
      A compensação de folga pode ser ligada ou desligada para este modo. Depois que o incremento é definido, o visor
      mostra o incremento em graus no canto superior esquerdo da tela e o número total de graus movidos na
      superior direito do visor. O total de graus movidos é redefinido para 0 após uma rotação completa, portanto, esse número sempre será
      entre 0 e 360.

      Os incrementos de movimento predefinidos podem ser definidos de duas maneiras:

      1. Graus: Especifique um número de graus para cada movimento. O número de graus pode ser qualquer número positivo,
         incluindo graus fracionários e 0 (0 obviamente resultará em nenhum movimento).

      2. Lados (ou dentes): Especifique o número de lados de um polígono, ou seja, o número de dentes de uma engrenagem; o controlador
         calculará o número necessário de graus por incremento.

      A compensação de folga pode ser ligada ou desligada para este modo.

      Você deve ativar a compensação de folga para este modo, a menos que faça etapas de índice em apenas uma direção. Observação
      também que (independentemente da configuração de folga) é considerado uma boa prática fazer movimentos de índice em apenas um
      direção para melhor precisão de usinagem.


   MODO JOG:

      O modo Jog move o motor de passo em incrementos de 1, 10 ou 100 passos na direção CW ou CCW. Retaliação
      compensação pode ser ligada ou desligada para este modo.

      Você deve ativar a compensação de folga para este modo, a menos que faça passos de jog em apenas uma direção.


   MODO DE ARCO:

      O modo de arco se move para frente e para trás entre uma posição inicial e uma posição final. Quando o modo de arco é selecionado, o
      a posição da mesa naquele momento é definida como a posição inicial, então você deve mover a mesa para o arco desejado
      posição inicial antes de selecionar este modo. O método sugerido é primeiro usar o modo de grau para mover o
      tabela para a posição inicial aproximada e, em seguida, use o modo jog para ajustar a posição inicial desejada.

      Uma vez selecionado o modo de arco, a posição final pode ser definida de maneira semelhante:

      1. Por graus: Insira o número de graus para girar no sentido horário a partir da posição atual. quando você entra com o numero de graus a mesa
      imediatamente vai para essa posição
      

   mais graus o
         mesa irá girar imediatamente para essa posição.

      2. Em seguida, mova em passos de jog (seja no sentido horário ou anti-horário) para ajustar a posição final desejada.

      Para resumir:

           - use o modo Graus para mover para a posição inicial aproximada
           - use o modo Jog para ajustar a posição inicial
           - entrar no modo Arco
           - use Graus para definir a posição final do arco
           - se necessário, use Jog para ajustar a posição final

      Depois de definir as posições inicial e final (elas serão exibidas no visor), pressione a tecla Go para mover
      o arco definido; o visor mostrará a direção do próximo movimento. Cada pressionamento da tecla Go moverá para o final
      do arco e depois parar; pressionar a tecla Go novamente moverá em sentido inverso para a outra extremidade do arco. Retaliação
      compensação pode ser ligada ou desligada para este modo.

      Você deve ativar a compensação de folga para este modo, a menos que faça um movimento de arco em apenas uma direção.

   MODO CONTÍNUO:

      Este modo move o motor continuamente na direção CW ou CCW. A compensação de folga NÃO funciona
      neste modo, e o status de compensação de folga não é mostrado no menu de exibição para este modo independentemente
      da configuração.

      Este modo inclui uma opção para definir velocidade, aceleração e modo de parada. O visor LCD para este modo
      se parece com isso:

                +--------------------+
                |CONTÍNUO [tecla de parada]| [stopkey] indica a configuração atual do modo de parada
                |sp= 80%=1840 ac=1000| sp é a % da configuração de velocidade máxima e a velocidade resultante,
                |C=configurações D=PARAR| acis a configuração de aceleração atual
                |A=CW B=CCW #=SAIR|
                +--+-----------------+

      Neste modo, você pode definir a velocidade do motor como uma porcentagem da configuração de velocidade máxima. Esta configuração de % aplica-se apenas a
      modo de operação contínua. No entanto, esta configuração é armazenada, portanto, se alterada, o valor alterado será restaurado em
      a próxima execução do programa. A configuração sp pode ser qualquer número inteiro > 0, incluindo números maiores que 100%.

      Inserir um % sp maior que 100% é útil ao tentar determinar a velocidade útil máxima do motor. Neste modo
      diferentes combinações de aceleração e velocidade podem ser testadas com relativa rapidez. Se você estiver usando esta opção
      para ajudar a determinar a velocidade máxima ideal do motor, certifique-se de atualizar esse valor no modo de configurações. Observe que
      a escolha do modo de parada afeta o valor da velocidade máxima conforme explicado abaixo.

      Modos de parada de execução contínua:

      A biblioteca AccelStepper.h usada com este programa não possui um método integrado para acelerar e, em seguida,
      correndo a uma velocidade definida. Para emular isso, o modo de execução contínua simplesmente define uma posição final de rotação
      como o maior número possível (então "contínuo" é na verdade "contínuo por vários dias", que é o mesmo
      coisa para uso prático).

      O problema então se torna: como parar a rotação contínua sob demanda? O método óbvio de esperar por um teclado
      O pressionamento de tecla tem a desvantagem de que a varredura do teclado apresenta um tempo de atraso bastante grande, o que resulta em
      reduzindo a velocidade máxima de funcionamento utilizável. A solução ideal pode ser usar uma interrupção, mas ainda não consegui
      para fazer este trabalho. Interinamente, este programa oferece três opções para interromper o modo contínuo;
      essas opções são definidas e salvas em Configurações. As opções são as seguintes:

      Opção Opção
      Número Tipo Comentários
      ====== =================== =========================== ==============================================
        1 tecla de parada Pressione uma tecla definida no teclado.
                                    - funciona de forma confiável
                                    - pára com desaceleração
                                    - limita a velocidade prática máxima

        2* detectar pressionamento de tecla Detecta um pressionamento de tecla diretamente sem escanear todo o teclado
                                    - funciona, mas não de forma confiável
                                        - pode exigir várias teclas pressionadas para funcionar; eu obtenho melhores resultados
                                          quando mantenho a tecla pressionada por 1 segundo antes de soltar
                                    - pára com desaceleração
                                    - não limita a velocidade prática máxima

        3 reset Pressione o botão reset Arduino para parar
                                    - funciona de forma confiável
                                    - PÁRA IMEDIATAMENTE - sem desaceleração
                                    - não limita a velocidade prática máxima
                                    - resulta na reinicialização do programa


    * A detecção de pressionamento de tecla está essencialmente tratando uma tecla do teclado como um "botão" que não é ideal de
      um ponto de vista eletrônico/hardware, embora funcione (mais ou menos).


    ==================================================== =========================

  =========================

    Comentários sobre este programa:

     - variáveis int começam com letra minúscula
     - variáveis flutuantes começando com uma letra maiúscula
     - você pode ver comentários com "debug" neles; estas são notas para mim mesmo para verificar ou remover o código do programa.
       Você provavelmente os encontrará em versões beta do programa, ou posso ter esquecido de remover alguns deles.

    Se estiver usando bipe opcional:
     - Conecte o alto-falante ou a campainha piezo ao pino 13 e ao aterramento
     - Ajuste a frequência entre 2000 - 5000 para o tom desejado, definindo a variável beepFrequency

    Possibilidade de estouro nas variáveis de contagem de passos improvável:

        Quando o motor de passo aciona a mesa rotativa em uma rotação completa e, em seguida,
        continuar girando, a contagem de etapas do AccelStepper continuará a se acumular. Em teoria,
        se houver rotações suficientes, a variável de contagem de passos pode estourar, levando a erros de programa.
        No entanto, considere o seguinte: suponha um "pior cenário" de um motor de passo de 400 passos com
        micropasso definido para 64 e uma relação de transmissão de 40; então

            400 x 64 x 40 = 1.024.000

            A variável de contagem de passos é um int long (valor máximo possível 2.147.483.647; isso significa
            a mesa teria que girar 2.147.483.647/1.024.000 ≈ 2.097 vezes e isso é altamente
            improvável de acontecer na prática real. Conseqüentemente, este programa não faz nenhuma verificação de erros
            para esta possibilidade.

      Alterações de revisão:

           Rev.4.60 - arredondamento removido em cálculos de passo; isso já é feito pelo AccelStepper.h
                    - as configurações do programa agora são todas indefinidas no primeiro uso
                    - opção adicionada no início para uma rotação inicial para remover a folga e definir a direção lógica
                    - moveToTarget modificado para incluir correção de folga
                    - adicionado indicador de ativação/desativação de folga para exibir (símbolo de seta para trás)
                    - texto de exibição modificado para consistência

           Rev.4.61 - revisar o modo Jog para usar moveToTarget (sub-rotina de movimento "padrão")
           Rev.4.63 - configurações iniciais definidas para valores "conservadores"
                    - muitas mudanças de menu para tornar os menus mais consistentes
                    - alterações de menu para reduzir os níveis de menus
                    - o modo jog muda para fazer o modo jog funcionar com o modo arco
                    - sub-rotina única usada para movimento do motor nos modos índice, jog e arco
           Rev.4.64 - adicionadas opções selecionáveis para método de parada de operação contínua
                          - tecla de parada definida
                          - detectar pressionamento de tecla
                          - reiniciar
           Rev.4.65 - As configurações agora são lidas da memória a cada início de programa
                    - patch rápido para evitar que os bits restantes quebrem a configuração do modo de parada
                    - bugs corrigidos na movimentação por Sides
           Rev.4.66 - bug corrigido na exibição de "Movendo" dos lados não limpando
                    - edições adicionais para comentários introdutórios
                    - exibição revisada para mostrar movimentos de indexação (contagem de passos removida
                      e outras alterações para melhorar a clareza)
           Rev.4.67 - variável armazenada "configurações alteradas" não utilizada removida
                    - adicionado bipe ao final das configurações
                    - removido código de depuração antigo
                    - adicionado "Porcentagem de velocidade máxima" às configurações (caso contrário, há um aleatório
                      valor para usuários iniciantes)
                    - bug corrigido na exibição do menu Jog
                    - menu de execução contínua aprimorado para remover a opção de tecla de parada na exibição do modo [redefinir]
           Rev.4.68 - refatoração de código para melhorar a clareza do fluxo do programa e simplificar o código
                    - entrada de grau de arco agora mostra 2 casas decimais
                    - entrada da posição do arco alterada:
                            - graus e jog soma juntos em vez de redefinir
                            - movimento imediato após a entrada do grau para permitir o ajuste fino da posição final
                    - opção adicionada ao menu de execução contínua para definir velocidade, acelerações e modo de parada
                    - opções de bipe expandidas para escolher independentemente o bipe ao iniciar e o bipe ao parar
                    - comentários explicativos atualizados acima
           Rev.4.69 - bug de exibição corrigido no movimento do índice quando o número de graus por movimento > 360
                    - código revisado para evitar o movimento do arco quando o número de graus inserido = 0,0
*/

#include <AccelStepper.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <EEPROM.h>
#include <Wire.h> 
// Length of password + 1 for null character
#define Password_Length 7
// Character to hold password input
char Data[Password_Length];
// Password
char Master[Password_Length] = "159753";
  
// Counter for character entries
byte data_count = 0;
 
// Character to hold key input
char customKey;
                     
String ProgramName =  " Divisor Eletronico ";  // Name of this program
String VersionNumber ="V1.1  by  NR ELETRON";   // The version Number of this program

// SET indicates a variable that will be stored in EEPROM if changed.
//     The variable settings below will be used unless changed via the
//     program Settings function.


int stepsPerFullRotation = 200;           // SET Number of *full* steps per full 360 degree rotation for your motor
int microStepping = 1;                    // SET microsteps per full step; 1,2,4,8,16,etc.
float TableRatio = 1.0;                   // SET TableRatio for indexer = 26.851239669 for my hardware
int backlash = 0;                         // SET Number of microsteps needed to cancel out backlash
boolean backlashOn = false;               // SET backlash correction is switched on (true) or off (false)
//                                               - set to 0 if no backlash correction is desired
boolean beepStart = false;                // SET beep on start of a move (true=ON, false=OFF)
boolean beepHalt  = false;                // SET beep on completion of a move (true=ON, false=OFF)
boolean start = 1;
boolean halt = 0;
byte relePin = 12;
byte beepPin = 13;                        // the pin to which the beeper is connected
int beepFrequency = 4000;                 // the beep audio frequency
unsigned long timeDelay = 1000;  // Variável para armazenar o valor do delay
float MicroStepsPerFullRotation = 0.0;     // actual value calculated when values saved/retrieved from EEPROM

//stepper motor settings
/* SET maximum stepper speed.
    Per the AccelStepper documentation: "The fastest motor
    speed that can be reliably supported is about 4000 steps per second
    at a clock frequency of 16 MHz on Arduino such as Uno etc.
*/
float StepperMaximumSpeed = 500.0;        // SET maximum allowed stepper speed
float StepperAcceleration = 100.0;        // SET acceleration rate for stepper motor
int percentMaxSpeed = 100;                // SET percentage of maximum speed to use for reduced speed setting
int continuousRunStopMode = 1;            // SET the method for stopping continuous running (see program comments above)
String stopMode[] = {"Botao", "Reset" };  //Names of the stop modes
String prompt = "";

int clockDir = 1;                         // Direction of rotation initially set to clockWise
int clockWise = 1;                        // clockwise direction
int counterClockWise = -1;                // counter-clockwise direction
boolean stopFlag = false;                 // flag to show whether the stopKey was used to stop the motor

// Set up key pad
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'.', '0', '#', 'D'}
};
byte rowPINS[ROWS] = {8, 9, 10, 11};
byte colPINS[COLS] = {4, 5, 6, 7};
//byte rowPINS[ROWS] = {7, 6, 5, 4};
//byte colPINS[COLS] = {8, 9, 10, 11};

Keypad kpd = Keypad(makeKeymap(keys), rowPINS, colPINS, ROWS, COLS);

LiquidCrystal_I2C lcd(0x27,20,4);   // set the LCD address to 0x20 for a 16 chars and 4 line display
//                                       some displays may use 0x3F for the address.
//                                       Connections: SCL->A5, SDA->A4, VCC->+5, Gnd->Gnd


// stepper motor
const int stp = 2;                // connect pin 2 to step
const int dir = 3;                // connect pin 3 to dir
// Define a stepper and the pins it will use
AccelStepper stepper(1, stp, dir);

float Degrees = 0.0;                       // Number of degrees in a move
float TotalDegrees = 0.0;                  // total Number of degrees moved
float StepsPerIncrementTheoretical = 0.0;  // Number of *theoretical* microsteps to move (can be a fractional Number)
float TotalStepsTheoretical = 0.0;         // Theoretical total Number of steps moved

long stepToMoveTo = 0;                     // Target step value for the next move
//                                            This information is needed for backlash correction. On initial start-up,
//                                            the clockDir is undefined.
char key = kpd.getKey();

//Array simbolo grau
byte grau[8] ={ B00001100,
                B00010010,
                B00010010,
                B00001100,
                B00000000,
                B00000000,
                B00000000,
                B00000000,};

byte degree[8] = {
         B01100,
         B10010,
         B10010,
         B01100,
         B00000,
         B00000,
         B00000,
         B00000
};


//=====================================================================================================
//=====================================================================================================


void setup() 

{
  pinMode(relePin,OUTPUT);
  //debug Serial.begin( 9600 );
  //debug Serial.println("ready");

  getSettings();                //Read the stored program settings

  lcd.init(); // initialize the lcd
  //lcd.setBacklightPin(3,POSITIVE);
  lcd.setBacklight(HIGH);
  lcd.backlight();   // turn on backlight
  lcd.createChar(0, grau); 
  lcd.createChar(2, degree);

  // Print welcome message and greeting menu to the LCD.
  lcd.setCursor(0, 0); lcd.print(ProgramName);
  lcd.setCursor(0, 1); lcd.print(VersionNumber);
  lcd.setCursor(0, 2); lcd.print(" Rotacao  inicial ? ");
  lcd.setCursor(0, 3); lcd.print("#=Menu  A=Dir  B=Esq");
  makeBeep(halt);

  stepperInitialize();     //reset stepper settings, steps and degrees to initial values
  choiceInitialize();           //select choice from greeting menu



} //end Setup

//=====================================================================================================
//=====================================================================================================

void loop() {


  stepperInitialize();     //reset stepper settings, steps and degrees to initial values
  mainMenu();            //display the main menu
  /*
    Main menu choice values are:

    key  value
    ---  -------------------------
     1   move by degrees
     3   move by sides or teeth
     4   jog move
     6   arc move
           end set degrees
           end set jog
     7   continuous move
     9   update settings
  */

  key = NO_KEY;        //clear exit from previous menu
  while (key != '#')   //select choice from main menu
  {
    key = kpd.getKey();
    switch (key)
    {
      case NO_KEY:
        break;

      case '1':                    //Move by degrees
        Degrees = updateNumber("  Grau por divisao  ", 0, 0);
        StepsPerIncrementTheoretical = Degrees / 360.0 * MicroStepsPerFullRotation;
        indexMove();
        key = '#';                //exit this loop
        break;

      case '3':                   //Move by sides
        Degrees = 360.0 / (float) updateNumber("    Num. divisao    ", 0, 0);
        StepsPerIncrementTheoretical = Degrees / 360.0 * MicroStepsPerFullRotation;
        indexMove();
        key = '#';               //exit this loop
        break;

      case '4':                  //Jog move
        getJog();
        key = '#';               //exit this loop
        break;

      case '6':                 //Arc movement
        choiceArc();
        key = '#';              //exit this loop
        break;

      case '7':                 //Continuous movement
        choiceContinuous();     //choose options for continuous running
        key = '#';              //exit this loop
        break;

      case '9': 
      key  = NO_KEY;
      lcd.clear();
      lcd.print("DIGITE A SENHA PARA ");
      lcd.setCursor(0,1);
      lcd.print(" ALTERAR PARAMETROS ");
      lcd.setCursor(0,3 );   
      lcd.print("#=MENU");       
      delay(1000); 
      lcd.clear();
      lcd.print("Senha:");
      delay(500);
      key = kpd.getKey(); 
      while (key!= '#'){
        key = kpd.getKey(); 
      if (key!=NO_KEY) {
    // entra com a tecla digitada no array para incrementar o contador
    Data[data_count] = key;
    lcd.setCursor(data_count, 1);
    lcd.print("*");
    data_count++;
      }
    
  // verifica se o comprimento da senha foi atingido
  if (data_count == Password_Length - 1) {
    //lcd.clear();
 
    if (!strcmp(Data, Master)) {      // Se a senha estiver correta
      lcd.clear();
      lcd.print("  ACESSO LIBERADO!  ");
      delay(800);
      lcd.setCursor(0,1);
      lcd.print("   SEJA BEM VINDO!  ");
      delay(1500);
      lcd.clear();
      clearData();
     Settings();// acessa o menu de configurações
    }     
    else {// Se a senha estiver incorreta
      lcd.clear();
      lcd.print("  SENHA INCORRETA   ");
      delay(1000);
      lcd.setCursor(0,2);
      lcd.print("  TENTE NOVAMENTE!  ");
      delay(1500);
      key = NO_KEY;
      clearData();     //Limpa os dados da variavel Data
      break;
      }
      lcd.clear();
            }  
          }key = '#';              
          break;  //exit this loop
        } 
      }          

    }  

void clearData() {
  // vai para o array e limpa a variavel data
  while (data_count != 0) {
    Data[data_count--] = 0;
  }//end switchcase
} //end loop  
                                                                                               
//=====================================================================================================
//=====================================================================================================

/*  updateNumber gets a float value with the prompt string provided. If a new number is not
    entered then the current value of the float is returned.
    To  get an integer Number use

         int getNumber("prompt", float someinteger, 0);

    Screen display looks like this:

         +--------------------+
         | Provided prompt str|
         | Value =            |
         |                    |
         | #=ENTER     D=CLEAR|
         +--------------------+

*/





float updateNumber(String prompt, float FloatValue, int decPlaces)      //decPlaces is the number of decimal places to display
{
  float Num = 0.0;
  float Decimal = 0.0;
  float DecNum = 0.0;
  int counter = 0;
  lcd.clear();
  lcd.print(prompt);
  lcd.setCursor(0, 1); lcd.print("VALOR=  ");

  lcd.print(FloatValue, decPlaces);

  lcd.setCursor(0, 3); lcd.print("#=Entra      D=Limpa");

  lcd.setCursor(8, 1);
  boolean decOffset = false;
  char key = kpd.getKey();

  while (key != '#')
  {
    switch (key)
    {
      case NO_KEY:
        break;

      case '.':
        if (!decOffset)
        {
          decOffset = true;                       //Set Decimal flag and print Decimal point (but not if already printed)
          lcd.print(key);
        }
        break;

      case 'D':                                   //Clear data entry and reset Decimal point flag
        Num = 0.0;
        lcd.setCursor(8, 1);
        lcd.print("            ");      //clear data field with spaces
        lcd.setCursor(8, 1);
        decOffset = false;
        break;

      case '0': case '1': case '2': case '3': case '4':
      case '5': case '6': case '7': case '8': case '9':

        if (Num == 0.0)                            //Clear data entry field if new entry
        {
          lcd.setCursor(8, 1);
          lcd.print("            ");      //clear data field with spaces
          lcd.setCursor(8, 1);
        }


        if (!decOffset)
        {
          Num = Num * 10.0 + (key - '0');
          lcd.print(key);
        }
        else if ((decOffset) && (counter <= 4))     //Counter Number = Number of Decimal places minus one
        {
          Num = Num * 10.0 + (key - '0');
          lcd.print(key);
          counter++;
        }
        break;
    }    //end switchcase
    DecNum = Num / pow(10, counter);
    key = kpd.getKey();
  }    //end while not #

  if (DecNum != 0) {
    return DecNum;        //return new number if one is entered
  }
  else
  {
    return FloatValue;   //return the original number if no change
  }
  return DecNum;
}  //end getNumber


// getBoolean toggles a yes/no or true/false and returns the result.
boolean getBoolean(String prompt, boolean flip)
{
  lcd.clear();
  lcd.home();
  lcd.print(prompt);
  lcd.setCursor(0, 1); lcd.print("VALOR=  ");
  lcd.setCursor(8, 1); if (flip) {                   //If the beep setting is currently set to True
    lcd.print("ON ");
  } else {
    lcd.print("OFF");
  }
  lcd.setCursor(0, 3); lcd.print("#=Entra     D=Altera");

  char key = kpd.getKey();

  while (key != '#')
  {

    switch (key)
    {
      case NO_KEY:
        break;

      case 'D':                                   // Toggle boolean value
        flip = !flip;
        lcd.setCursor(8, 1); if (flip) {
          lcd.print("ON ");
        } else {
          lcd.print("OFF");
        }
        break;
    }  //end switchcase

    key = kpd.getKey();

  }  //end while
  return flip;
}  //end getBoolean



void mainMenu()         //The initial menu for the system
{
  lcd.clear();
//                                "                    "
  lcd.setCursor(0, 0);  lcd.print("1:Grau   3:Divisoes ");
  lcd.setCursor(0, 1);  lcd.print("4:Passo  6:Alternado");
  lcd.setCursor(0, 2);  lcd.print("7:Movimento continuo");
  lcd.setCursor(0, 3);  lcd.print("9:Definicoes"          );

} //end mainMenu



void choiceInitialize()   //select choice from greeting menu
{


  while (key != '#')
  {
    key = kpd.getKey();
    switch (key)
    {

      case NO_KEY:
        break;
      case 'A': //Move one full rotation CW
        {
          stepperInitialize();
          TotalStepsTheoretical = MicroStepsPerFullRotation;
          moveToTarget();
          break;
        }
      case 'B': //Move one full rotation CCW
        {
          stepperInitialize();
          TotalStepsTheoretical = -MicroStepsPerFullRotation;
          moveToTarget();
          break;
        }

    }      // end case
  }      // end while choice != #
}  //end choiceInitialize



void jogMenu()         //Menu for jog entry - used for jog move and arc end setting by jog
{

  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("Passo:  ");
  if (backlashOn) {
    lcd.print(char(127));
  };             //Include a back-arrow symbol if backlash is on

  //print the current steps and degrees totals
  lcd.setCursor(8, 0); lcd.print("           ");
  lcd.setCursor(8, 0); lcd.print(TotalStepsTheoretical, 0);
  /*                  */lcd.print(" "); lcd.print(TotalDegrees, 1); lcd.write((byte)0);


  lcd.setCursor(0, 1);
  for (int i = 1; i < 4; i++)
  {
    lcd.print((float)i, 0); lcd.print("=+"); lcd.print((float)pow(10, i - 1), 0); lcd.print(" ");
  }

  lcd.setCursor(0, 2);
  for (int i = 4; i < 7; i++)
  {
    lcd.print((float)i, 0); lcd.print("=-"); lcd.print((float)pow(10, i - 4), 0); lcd.print(" ");
  }

  lcd.setCursor(0, 3); lcd.print("#=Menu");

}



void getJog()                                      //Calculate jog movements
{

  jogMenu();                                       //display the jog menu

  char key = kpd.getKey();
  while (key != '#')
  {
    key = kpd.getKey();
    switch (key)
    {
      case NO_KEY: break;

      case '1': case '2': case '3':
        {
          StepsPerIncrementTheoretical = pow(10.0, (float)(key - '0') - 1.0);
          TotalStepsTheoretical = TotalStepsTheoretical + StepsPerIncrementTheoretical;
          TotalDegrees = (TotalStepsTheoretical / MicroStepsPerFullRotation) * 360.0;
          lcd.setCursor(8, 0); lcd.print("           ");
          lcd.setCursor(8, 0); lcd.print(TotalStepsTheoretical, 0);
          /*                  */lcd.print(" "); lcd.print(TotalDegrees, 1); lcd.write((byte)0);
          moveToTarget();
          break;
        }

      case '4': case '5': case '6':
        {
          StepsPerIncrementTheoretical = -(pow(10.0, (float)(key - '0') - 4.0));
          TotalStepsTheoretical = TotalStepsTheoretical + StepsPerIncrementTheoretical;
          TotalDegrees = (TotalStepsTheoretical / MicroStepsPerFullRotation) * 360.0;

          lcd.setCursor(8, 0); lcd.print("           ");
          lcd.setCursor(8, 0); lcd.print(TotalStepsTheoretical, 0);
          /*                  */lcd.print(" "); lcd.print(TotalDegrees, 1); lcd.write((byte)0);
          moveToTarget();
          break;
        }

      case '#':
        break;
    }
  } //end while
}  //end getJog


void continuousMenu()
{
  //LCD LINE 0
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("CONTINUO ["); lcd.print((String) stopMode[continuousRunStopMode]); lcd.print(']');

  //LCD LINE 1 - note extra spaces to clear data fields
  lcd.setCursor(0, 1);  lcd.print("sp= ");
  lcd.setCursor(3, 1);  lcd.print(float (percentMaxSpeed), 0); lcd.print("%=     ");
  lcd.setCursor(8, 1);  lcd.print( (percentMaxSpeed / 100.0) * StepperMaximumSpeed, 0);
  lcd.setCursor(13, 1); lcd.print("ac=    ");
  lcd.setCursor(16, 1); lcd.print(float (StepperAcceleration), 0);

  //LCD LINE 2
  lcd.setCursor(0, 2); lcd.print("C=definic.          ");
  if (continuousRunStopMode < 1)                //If stop mode != reset then print stop-key option
  {
    lcd.setCursor(14, 2); lcd.print("D=STOP");
  }
  else
  {
    lcd.setCursor(13, 2); lcd.print(":reset:");
  }

  //LCD LINE 3
  lcd.setCursor(0, 3); lcd.print("A=Dir  B=Esq        ");
  if (continuousRunStopMode < 1)                  //If stop mode != reset then print EXIT option
  {
    lcd.setCursor(14, 3); lcd.print("#=Menu");
  }
  else
  {
    lcd.setCursor(13, 3); lcd.print(": STOP:");
  }
}

void choiceContinuous()
{
  continuousMenu();

  while (key != '#')    //select choice from continuousMenu
  {
    key = kpd.getKey();
    switch (key)
    {
      case NO_KEY:
        break;

      case 'A': //Move clockWise
        {
          //Reset the maximum stepper speed as a percentage of the stored maximum
          //StepperContinuousSpeed = (percentMaxSpeed / 100.0) * StepperMaximumSpeed;
          digitalWrite(relePin, HIGH);
          delay(timeDelay);           
          accelerateThenRun(StepperAcceleration, (percentMaxSpeed / 100.0) * StepperMaximumSpeed , clockWise, 'D');
          digitalWrite(relePin, LOW);
          delay(timeDelay);           
          makeBeep(2);
          delay(200);

          break;

        }
      case 'B': //Move counterClockWise
        {

          //Reset the maximum stepper speed as a percentage of the stored maximum
          //StepperContinuousSpeed = (percentMaxSpeed / 100.0) * StepperMaximumSpeed;
          digitalWrite(relePin, HIGH);
          delay(timeDelay);          
          accelerateThenRun(StepperAcceleration, (percentMaxSpeed / 100.0) * StepperMaximumSpeed , counterClockWise, 'D');
          digitalWrite(relePin, LOW);
          delay(timeDelay);          
          makeBeep(2);
          delay(200);
       
          break;
        }

      case 'C': //Set new percent of max speed
        {
          choiceSettingsContinuous();
          continuousMenu();
          key = NO_KEY;                       //clear # from settings menu
          break;
        }  //end case C


      case '#': //Exit
        {
          break;
        }


    }      // end case
  }      // end while choice != #
}  //end choiceContinuous()


//Sub-menu for settings in Continuous mode
void choiceSettingsContinuous()
{
  //Set percent of maximum speed
  percentMaxSpeed = updateNumber(" % de vel. max:", percentMaxSpeed, 0);

  //Set acceleration value
  StepperAcceleration = updateNumber("Taxa aceleracao:", StepperAcceleration, 0);

  //Set stop mode
  getStopMode();

  putSettings();                            //save the new values to permanent storage

} // end choiceSettingsContinuous


void arcMenu()
{
  lcd.clear();
  lcd.print("Movimento Alternado");
  if (backlashOn) {
    lcd.print(char(127));
  };             //Include a back-arrow symbol if backlash is on

  //if (TotalStepsTheoretical == 0)                  //show next rotation direction
  //{
  //  lcd.setCursor(8, 1); lcd.print ("Or>>");
  //}
  //else
  //{
  lcd.setCursor(8, 1); lcd.print ("<<Esq");
  //}

  lcd.setCursor(2, 1); lcd.print (0.0, 2); lcd.write((byte)0); //print 0.0 start position
  lcd.setCursor(14, 1); lcd.print (TotalStepsTheoretical / MicroStepsPerFullRotation * 360.0, 2); lcd.write((byte)0);                                                 //print value
  lcd.setCursor(0, 2); lcd.print ("Def: B=Grau C=Passo");
  lcd.setCursor(0, 3); lcd.print ("#=Menu      A=Inicio");

}


void choiceArc()
{
  arcMenu();

  while (key != '#')    //select choice for arc move
  {
    key = kpd.getKey();
    switch (key)
    {
      case NO_KEY:
        break;

      case 'A': //Move back and forth in arc; current position is start position
        {
          if (TotalStepsTheoretical > 0)                          // If stepper is at end of arc
          {
            //clockDir = counterClockWise;
            //TotalStepsTheoretical = -TotalStepsTheoretical;       // Set next target position back to start of arc
            StepsPerIncrementTheoretical = TotalStepsTheoretical;   //save current value of StepsPerIncrementTheoretical
            TotalStepsTheoretical = 0.0;
            lcd.setCursor(8, 1); lcd.print ("Dir>>");              // Set direction for *next* move
          }
          else                                                    //else stepper is at start of arc
          {
            //clockDir = clockWise;
            //TotalStepsTheoretical = -TotalStepsTheoretical;       // Reset target position back to TotalStepsTheoretical
            TotalStepsTheoretical = StepsPerIncrementTheoretical;
            lcd.setCursor(8, 1); lcd.print ("<<Esq");              //Set direction for *next* move
          }

          moveToTarget();                            //target is always TotalStepsTheoretical for moveToTarget

          break;

        }
      case 'B': //Set arc end position by number of degrees
        {
          TotalDegrees = updateNumber(" Grau mov.Alternado", TotalDegrees, 2);
          TotalStepsTheoretical =  TotalDegrees / 360.0 * MicroStepsPerFullRotation;
          StepsPerIncrementTheoretical = TotalStepsTheoretical;   // save the current value of TotalStepsTheoretical
          if (TotalDegrees != 0.0) {
            moveToTarget();           //Move immediately to the degree position
          }
          arcMenu();

          break;
        }

      case 'C': //Set arc end position by jog moving rotary table to desired position
        {
          getJog();
          StepsPerIncrementTheoretical = TotalStepsTheoretical;   // (debug - need this?) save the current value of TotalStepsTheoretical
          arcMenu();
          break;
        } //end case C

      case '#': //Exit
        {
          break;
        }

    }      // end switchcase
  }      // end while != #
}  //end choiceArc()


void Settings()   //Get the basic settings for the stepper motor, gear reduction, etc.
//Display the current value for each setting
//If no new Number is entered, keep the current value
{

  //Get Number of steps per full revolution of the stepper motor

  String prompt = "Passo por 360 ";
  prompt +=  char(223);               //degree symbol
  prompt += ":";
  stepsPerFullRotation = updateNumber(prompt, stepsPerFullRotation, 0);

  //Get the micro-stepping setting
  microStepping = updateNumber("Valor  micropasso:", microStepping, 0);


  //Get the table (gear) ratio
  TableRatio = updateNumber("Relacao transmissao:", TableRatio, 6);

  //Get the backlash correction
  //If a number is entered for backlash correction, it will be stored even if backlash correction is turned off.
  backlashOn = getBoolean("Correc. backlash?", backlashOn);
  if (backlashOn) // If backlash correction is switched on
  {
    backlash = updateNumber("Valor backlash :", backlash, 0);
  }

  //Set start beep on or off
  beepStart = getBoolean("Beep ao iniciar?", beepStart);

  //Set halt beep on or off
  beepHalt = getBoolean("Beep ao parar?", beepHalt);

  //Get the maximum motor speed
  StepperMaximumSpeed = updateNumber("Vel. max.  motor:", StepperMaximumSpeed, 0);

  //Get the motor acceleration
  StepperAcceleration = updateNumber("Relacao acelerac.:", StepperAcceleration, 0);

  //Get the % of maximum speed for continuous run
  percentMaxSpeed = updateNumber("% velocid.MAX:", percentMaxSpeed, 0);

  //Get the time of delay to turn on the auxiliary relay
  timeDelay = updateNumber("Tempo delay(ms):", timeDelay, 0);



  //Get the continuousRunStopMode
  getStopMode();

  putSettings();                         // Save the new settings to EEPROM
  makeBeep(halt);

}  //end settings


void getStopMode()
{
  lcd.clear();
  lcd.print("Modo continuo-stop  ");
  lcd.setCursor(0, 1); lcd.print("Modo = ");
  lcd.setCursor(0, 3); lcd.print("#=Entra    D=Alterna");


  int i = continuousRunStopMode;
  if (i < 0 || i > 1) {
    i = 0; //If stray bits are read from storage, default to a true value
  }


  lcd.setCursor(8, 1); lcd.print("            ");        //Print the current mode value
  lcd.setCursor(8, 1); lcd.print((String) stopMode[i]);

  key = NO_KEY;                 //Clear previous # keypress
  while (key != '#')
  {
    key = kpd.getKey();

    switch (key)
    {
      case 'D':
        {
          i = i + 1;              //Increment i, if > 2 start over at 0
          if (i > 1) {
            i = 0;
          }
          continuousRunStopMode = i;
          lcd.setCursor(8, 1); lcd.print("            ");
          lcd.setCursor(8, 1); lcd.print((String) stopMode[i]);
        }

      case '#':
        break;
    }
  }
}

void getSettings()
{
  EEPROM.get(0, stepsPerFullRotation);    // 2 byte int
  EEPROM.get(2, microStepping);           // 2 byte int
  EEPROM.get(4, TableRatio);              // 4 byte float
  EEPROM.get(8, backlash);                // 2 byte int
  EEPROM.get(10, backlashOn);             // 1 byte boolean
  EEPROM.get(11, beepStart);              // 1 byte boolean
  EEPROM.get(12, beepHalt);               // 1 byte boolean
  EEPROM.get(13, StepperMaximumSpeed);    // 4 byte float
  EEPROM.get(17, StepperAcceleration);    // 4 byte float
  EEPROM.get(21, percentMaxSpeed);        // 2 byte int
  EEPROM.get(23, continuousRunStopMode);  // 2 byte int
  EEPROM.get(27, timeDelay);  // 4 byte Unsigned Long 

  // Set the total theoretical number of microsteps required for a full 360 degree revolution:
  MicroStepsPerFullRotation = (float) stepsPerFullRotation * (float) microStepping * TableRatio;

} //end getSettings

void putSettings()
{
  EEPROM.put(0, stepsPerFullRotation);        // 2 byte int
  EEPROM.put(2, microStepping);               // 2 byte int
  EEPROM.put(4, TableRatio);                  // 4 byte float
  EEPROM.put(8, backlash);                    // 2 byte int
  EEPROM.put(10, backlashOn);                 // 1 byte boolean
  EEPROM.put(11, beepStart);                  // 1 byte boolean
  EEPROM.put(12, beepHalt);                   // 1 byte boolean
  EEPROM.put(13, StepperMaximumSpeed);        // 4 byte float
  EEPROM.put(17, StepperAcceleration);        // 4 byte float - also changed/stored via choiceContinuous function
  EEPROM.put(21, percentMaxSpeed);            // 2 byte int - also changed/stored via choiceContinuous function
  EEPROM.put(23, continuousRunStopMode);      // 2 byte int
  EEPROM.put(27, timeDelay);  // 4 byte Unsigned Long 

  // Re-calculate the MicroStepsPerFullRotation from the updated values
  MicroStepsPerFullRotation = (float) stepsPerFullRotation * (float) microStepping * TableRatio;

}  //end putSettings

//Initialize the AccelStepper settings, and degree and step position variables
void stepperInitialize()
{
  // Initialize variables
  Degrees = 0.0;
  TotalDegrees = 0.0;
  stepToMoveTo = 0;                                         //Target position for stepper.moveTo()
  stepper.setCurrentPosition(0);                            // Set stepper current position and speed to zero
  TotalStepsTheoretical = 0.0;
  stepper.setMaxSpeed(StepperMaximumSpeed);
  stepper.setAcceleration(StepperAcceleration);
}


// indexMove calculates the theoretical step position and the end of the next move
void indexMove()
{
  lcd.clear();
  lcd.print("DIVISOES=");

  if (backlashOn) {
    lcd.print(char(127));
  };             //Include a back-arrow symbol if backlash is on

  lcd.setCursor(11, 0); lcd.print(Degrees, 2); lcd.write((byte)0);  //print degrees per index step



  lcd.setCursor(0, 1);   lcd.print("Posicao=");
  lcd.setCursor(11, 1); lcd.print(TotalDegrees, 2); lcd.write((byte)0);   //print total degrees moved

  lcd.setCursor(0, 3); lcd.print("#=Menu  A=Dir  B=Esq");

  while (key != '#')   // # will return to start menu
  {
    key = kpd.getKey();

    if (key == 'A')           // MOVE CLOCKWISE
    {

      TotalDegrees  = TotalDegrees + Degrees;
      // When making a full rotation, restart count at 360 degrees
      TotalDegrees = ((TotalDegrees / 360.0) - int (TotalDegrees / 360.0)) * 360.0;
      
      TotalStepsTheoretical = TotalStepsTheoretical + StepsPerIncrementTheoretical;

      lcd.setCursor(3, 2); lcd.print("Posicionando");
      lcd.setCursor(11, 1); lcd.print("        ");                          // clear print field
      lcd.setCursor(11, 1);
      lcd.print(TotalDegrees, 2); lcd.write((byte)0);

      moveToTarget();



      lcd.setCursor(3, 2); lcd.print("            ");

    }

    if (key == 'B')           // MOVE COUNTERCLOCKWISE
    {

      TotalDegrees  = TotalDegrees - Degrees;
      // When making a full rotation, restart count at 360 degrees
      TotalDegrees = ((TotalDegrees / 360.0) - int (TotalDegrees / 360.0)) * 360.0;
      TotalStepsTheoretical = TotalStepsTheoretical - StepsPerIncrementTheoretical;  // For reverse moves steps are negative

      lcd.setCursor(3, 2); lcd.print("Posicionando");
      lcd.setCursor(11, 1); lcd.print("        ");                          // clear print field
      lcd.setCursor(11, 1);
      lcd.print(TotalDegrees, 2); lcd.write((byte)0);

      moveToTarget(); 

      lcd.setCursor(3, 2); lcd.print("            ");

    }
  }      // end while not # loop
}

// Update display and move to the a target step number; apply backlash correction if
// rotation has reversed and backlash correction is on. Backlash correction is applied
// by resetting the stepper.currentPosition by an amount equal to the backlash correction
void moveToTarget()
{
  digitalWrite(relePin, HIGH);
  delay(timeDelay);  
  makeBeep(start);
  //Check to see if reversing direction
  if (clockDir == clockWise && TotalStepsTheoretical < stepper.currentPosition() )              //change from CW to CCW?
  {
    stepper.setCurrentPosition( stepper.currentPosition() + (backlashOn *  backlash) );         //apply backlash correction
    clockDir = counterClockWise;
  }

  if (clockDir == counterClockWise && TotalStepsTheoretical > stepper.currentPosition() )  //change from CCW to CW?
  {
    stepper.setCurrentPosition( stepper.currentPosition() - (backlashOn *  backlash) );         //apply backlash correction
    clockDir = clockWise;
  }


  /* debug include this code to enable stopKey
    while ( stepper.isRunning() && kpd.getKey() != 'D') //loop until motor stops or stopKey is pressed
    {
    stepper.run();
    }

    if (stepper.speed() != 0.0) {
    stopFlag = true; //If stopKey was used set the stopFlag
    }
    stepper.stop();                                           //Reset target for deceleration and then stop
  */
  
  stepper.moveTo(TotalStepsTheoretical);                      //Set target position for move
  stepper.runToPosition();
  delay(timeDelay);
  digitalWrite(relePin, LOW);
  delay(200);

  makeBeep(halt);

} //end moveToTarget


//*makeBeep beeps the specified number of times if the beeper function is switched on.
void makeBeep( int mode)
{
  if (mode == start && beepStart)                           //Beep at start if beep switched on
  {
    pinMode(beepPin, OUTPUT);  
   // digitalWrite(beepPin, HIGH);
    tone(beepPin, beepFrequency, 290);   //tone(pin,frequency,duration-milliseconds)
    delay(20);
    digitalWrite(beepPin, LOW);
  }
  if (mode == halt && beepHalt)                           //Beep at stop if beep switched on
  {
     pinMode(beepPin, OUTPUT);  
    digitalWrite(beepPin, HIGH);
    delay(50);
    //digitalWrite(beepPin, LOW); 
    tone(beepPin, beepFrequency, 290);   //tone(pin,frequency,duration-milliseconds)
    delay(340);
  }
}




/*Accelerate to designated speed and then continue running until key is pressed
         - if key is pressed then decelerate to a stop
         - if key pressed while decelerating then immediate stop

  The initial target position is the highest possible long int = 2,147,483,647

           Ignoring the acceleration phase, and assuming a highest possible speed of 4,000 steps/second
           this is

           2,147,483,647/4,000 = 536870 seconds or approx 6.2 days

           In other words, the motor will run "continuously" until the stop button is pushed, or stop by itself
           in 6.2 days (longer for lower maximum speeds). While this is not true continuous running, it should
           be a good compromise for rotary table use.

  acceleration = the acceleration rate in steps/sec/sec
  StepperMaximumSpeed = speed to accelerate to and then run at
  clockDir = direction of rotation  (CW=1, CCW=-1)
  stopKey = designated key to press to stop running

  When numsteps is negative rotation is reversed and speed becomes negative also; this is addressed
  by the clockDir variable.
*/
void accelerateThenRun(float acceleration, float StepperContinuousSpeed, int rotateDirection, char stopKey)
{
  makeBeep(start);
  switch (continuousRunStopMode)
  {
    case 0:    //stop with stopkey

      stepper.setCurrentPosition(0);                            //Initialize position and speed to zero for next start
      stepper.move(long (rotateDirection * 2147483647));        //Set direction; set target position to number that will not be reached

      stepper.setMaxSpeed(rotateDirection * StepperContinuousSpeed);
      stepper.setAcceleration(acceleration);


      while ( kpd.getKey() != stopKey )             //Press stop key to stop acceleration phase

      {
        stepper.run();
      }

      //decelerate to a stop
      stepper.stop();                                           //Reset target for deceleration
      stepper.runToPosition();
      makeBeep(halt);
      break;

    case 1:    //stop with detect key press

      //Variation Rev4.50b : Use a digital pin read to check for stop button in continuous run. You will need to hold the
      //  stop button down for 1 - 3 seconds. There is no immediate stop option, but there is deceleration to a stop.

      {
        stepper.setCurrentPosition(0);                            //Initialize position and speed to zero for next start
        stepper.move(long (rotateDirection * 2147483647));        //Set direction; set target position to number that will not be reached

        stepper.setMaxSpeed(rotateDirection * StepperContinuousSpeed);
        stepper.setAcceleration(acceleration);


        //while ( digitalRead(4) == HIGH )             //Press stop key to stop acceleration phase
        while ( PIND & 0b00010000)                     //Read pin 4 "directly" for fastest read

        {
          stepper.run();
        }

        //decelerate to a stop
        stepper.stop();                                           //Reset target for deceleration
        stepper.runToPosition();
        makeBeep(halt);
      }
      break;

    case 2:    //stop with reset

      stepper.setCurrentPosition(0);                            //Initialize position and speed to zero for next start
      stepper.move(long (rotateDirection * 2147483647));        //Set direction; set target position to number that will not be reached

      stepper.setMaxSpeed(rotateDirection * StepperContinuousSpeed);
      stepper.setAcceleration(acceleration);

      stepper.runToPosition();

      break;

  } //end switch case
}


