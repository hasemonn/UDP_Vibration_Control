# Let's get started UDP Connection!!
さぁ，準備はできているか．

ここから，mbedのUDP高速通信が始まる－．

## Preparation
- NUCLEO-F767ZI/F746ZG
- Linux or Mac or Windows (3 main OSs are covered, YES!!)

## Codes
このコードはSTMが用意するLow layerなライブラリを使ったUDP通信ライブラリである．
表面上，非常にコードは簡略化され，使いやすくなっている．
しかし，一度ソースコードを改変しようとしたならば，迷路に入り込んでしまうだろう．
もし，コードの改変が必要な場合はlwip.cから変更を試みてみると良い．

## Execute
コンパイルして，書き込む．
本システムは構造体で送受信を行うため，自分の送信したいデータで構造体を定義すること．
詳細は[ライブラリのReadme](https://github.com/crl-tdu/f7_simple_udp/tree/ba14cb17fe72ee0c3a9c9f224bb64dda44037c3f)を参照．

## Documentation
[井上温氏](https://github.com/ji1xcn)が誰にでもわかりやすい[パワポ](https://drive.google.com/file/d/14wTn8Dzvg_g3YRCOeK5HH12kM0BcsA9f/view?usp=sharing)を作ってくれている．
ここに感謝の意を表す．
F7 UDPを始める初心者はまずこれを見てみるとよい．

## Note
本コードは共同コーディング
者である[小林航大氏](https://github.com/orgs/crl-tdu/people/CRL-Kobayashi)が長い年月をかけて開発を行ったものを元にして，作成された．
ここに，感謝の意を表す．
また，[DAC-HAT](https://github.com/crl-tdu/DAC-HAT)と用いることで強力なモータ制御システムが構築できる．
モータ制御を行う方は，そちらも参照されたい．
