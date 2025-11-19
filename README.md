## Integrantes
Alexis Ronaldo Quirijota Rondo - RM: 560384 - 2TDSPS

Lucas Gomes de Araujo Lopes - RM: 559607 - 2TDSPA

Lucas Aurelio de Brito Chicote - RM: 559366 - 2TDSPA


## Introdução - MentalCheck
O MentalCheck é um aplicativo desenvolvido com foco em promover o equilíbrio emocional de trabalhadores, prevenindo casos de burnout e aumentando a autoconsciência sobre fatores que influenciam motivação, estresse, cansaço e satisfação profissional.

A proposta central do sistema é oferecer um método simples, rápido e inteligente para que colaboradores realizem check-ins diários sobre seu estado emocional, possibilitando o acompanhamento contínuo e a identificação de padrões comportamentais ao longo das semanas e meses.

Além disso, o projeto contribui para que gestores tenham acesso a métricas anônimas e agregadas, permitindo decisões mais estratégicas e humanizadas, sem violar a privacidade dos usuários.

## Descrição da Solução IOT
O projeto foi feito no Wokwi Simulator, utilizando a biblioteca "ThingSpeak", o arquivo "diagram.json" possui o esp32 e os potenciometros e o "sketch.ino" possui o código fonte.

O propósito principal da parte de IOT do nosso projeto é a vizualição de métricas relacionadas a saúde do usuário, o usuário teria algum tipo de equipamento, como algum smart watch, que mediria dados como
batimentos cardiacos ou estresse e geraria um gráfico/dashboard comparando seus valores durante o dia para saber quando o usuário esta mais estressado ou ansioso e também notificando o usuário quando o 
mesmo tiver com valores altos de estresse e recomendando um descanso ou algum contato com psicólogos da empresa para sua saúde mental.

## Dificuldades
Devido a falta do conhecimento necessário ou simulador capaz de medir o que precisamos, substituimos os medidores com potenciometros adaptados para simular niveis diferentes de batimentos cardiacos e
estresse do usuário e enviamos os dados relevantes para o thingspeak.

Devido a conexão única do Wokwi ao próprio WIFI deles, não foi possível testar o funcionamento da página web gerada pelo código, porém de acordo com nossos conhecimentos a página em si deve estar funcionando
e mostrando os dados necessários.
