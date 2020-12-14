# Let's get started UDP Connection!!
さぁ，準備はできているか．

ここから，mbedのUDP高速通信が始まる－．

# Preparation
- NUCLEO-F767ZI
- Linux or Mac

# Codes
このコードはSTMが用意するLow layerなライブラリを使ったUDP通信ライブラリである．
表面上，非常にコードは簡略化され，使いやすくなっている．
しかし，一度ソースコードを改変しようとしたならば，迷路に入り込んでしまうだろう．
もし，コードの改変が必要な場合はlwip.cから変更を試みてみると良い．

# Execute
コンパイルして，書き込む．

# Note
本コードは共同コーディング
者である[小林航大氏](https://github.com/orgs/crl-tdu/people/CRL-Kobayashi)が長い年月をかけて開発を行ったものを元にして，作成された．
ここに，感謝の意を表す．
また，[DAC-HAT](https://github.com/crl-tdu/DAC-HAT)と用いることで強力なモータ制御システムが構築できる．
モータ制御を行う方は，そちらも参照されたい．
