## 1. 検証の目的
VST SDK の MIDI 1.0 に関する仕様は良好にドキュメント化されている．
一方 MIDI 2.0 に関しては記述が不足しており，サポートされている MIDI 2.0 メッセージの範囲が不明確である．
更に，VST SDK は API であり，実際の動作はホスト (DAW) 側の実装による．
このため，Windows 版 Cubase 16 において，VST 3 プラグインから使用できる MIDI 2.0 の機能を検証した．

検証の観点は，プラグインにイベントやパラメータとして入出力できる MIDI 2.0 のメッセージの確認，
入出力メッセージに含まれる値の一貫性の確認である．

今回の検証は，基本的な機能検証のみであり，網羅的な全パラメータ範囲の試験，最大容量の確認，性能試験，
過負荷試験，長時間安定性試験は範囲外とする．
尚，筆者は試験結果に対して何らの保証を与えるものではない．
試験結果に誤りがある場合は遠慮なく指摘して頂けると幸いである．

## 2. 改版履歴

2026/12/10	初版．

## 3. 検証環境

検証環境を以下に示す． 
* Cubase 16.0.5, Build 174 (x64), Oct. 26 2026
* VST SDK 3.8.1
* Windows.MIDI.Services.Tools.0.99.96-preview.13-x64
* Windows.MIDI.Services.Transports.1.0.45-preview.13-x64

## 4. VST 3 の MIDI 関連アーキテクチャ

VST 3 プラグインの MIDI 関連アーキテクチャの概略を図 1 に示す．
図の VST 3 Processor の外側がホスト (Cubase 等の DAW) となる．MIDI ノート，ノート単位のコントロール，SysEx7 はイベントとしてプラグインに入力される．
MIDI 1.0 のチャネル単位のコントロールはパラメータとして入力される．
この場合，コントロール番号とパラメータ番号の対応は，プロセッサの IMidiMapping で規定し，ホストはパラメータ入力の際にこれを参照する．
プラグインは MIDI ノート，ノート単位のコントロール，SysEx7 をイベントとして出力する．
MIDI 1.0 のチャネル単位のコントロールも LegacyMIDICCOut によりイベントとして出力する．

{: align="center"}
![Fig1](figs/Fig1.png)
{: align="center"}
図1: VST 3 プラグインの MIDI 関連アーキテクチャの概略．
{: align="left"}

IMidiMapping2 は IMidiMapping のリプレースであり， MIDI 2.0 対応のために 2025/10 にリリースされた VST SDK 3.8.0 で追加された．
これはコントロールとパラメータの双方向の変換を規定する．
これの Midi1Controller は MIDI 1.0 のチャネル単位のコントロールとパラメータの対応関係，Midi2Controller は MIDI 2.0 RPN，NRPN とパラメータの対応関係を規定する．
IMidiMapping2 は現時点 (2026/12) では広く実装されているとは言い難い状況である．
また，Cubase 16 では，パラメータの入力は実装されているが，出力は未実装である．

Note Expression とは Cubase のキーエディタにおいて MIDI ノートに MIDI 1.0 のチャネル単位のコントロール，MIDI 2.0 のノート単位のコントロール，VST Note Expression (Cubase 独自，即ち MIDI と直接関係は無く Cubase 内部でのみ有効なノート単位のコントロール) を紐づける機能である．
尚，エディタ上で MIDI 1.0 のチャネル単位のコントロールをノートと紐づけても，ノート単位のコントロールにはならない．
ホストとプラグインは上記の内 MIDI 2.0 のノート単位のコントロールと VST Note Expression を NoteExpressionValueEvent や NoteExpressionIntValueEvent により入出力する．

## 5. 検証結果

Cubase 16 の VST 3 プラグインにおいて，サポートされている MIDI 2.0 メッセージとその入出力方法を以下の表に示す．

{: align="center"}
表 1: Cubase 16 における VST 3 プラグインの MIDI 2.0 機能検証結果．
{: align="center"}
![tbl1](figs/Tbl1.png)
{: align="left"}

* Cubase 16 の次のリリースにおいて，Registered Per-Note Controller, Assignable Per-Note Controller の
入出力イベントは NoteExpressionIntValueEvent に変更となる予定である.
* NoteOn メッセージの attribute は入力のみサポート．
attribute を含む NoteOn メッセージを Cubaseが受信した場合， kNoteOnEvent と NoteExpressionIntValueEvent がプラグインに入力される．
* NoteOff メッセージの attribute は未サポート．

## 6. VST 3 の MIDI イベントやパラメータに含まれる値の問題
### 6.1 問題の背景: MIDI 1.0 と 2.0 のプロトコル変換

以下の MIDI メッセージに含まれる値の bit 長は MIDI 1.0 と 2.0 プロトコルで異なる．
このため，MIDI 1.0 と 2.0 のプロトコル変換の際に，値の変換も必要となる．

* Poly Pressure
* Channel Pressure
* Pitch Bend
* Control Change
* Registered Controller (RPN) Messages 
* Assignable Controller (NRPN) Messages
* Note On/Off Velocity

[1] の Appendix D と [2] には，これらの値の変換方法が規定されている．
変換方法にはデフォルトの Min-Center-Max Scaling とオプションの Zero-Extension Scaling がある．

**Min-Center-Max Scaling**  
Min-Center-Max Scaling では，変換前後の最小値，中央値，最大値が各々対応する．
ここで中央値は (最大値+1) / 2 (除算は切り捨) である．
Min-Center-Max Scaling はこれをビットシフト演算で実現する．
長い bit 長の値を短い bit 長に変換する場合 (downscaling) は右ビットシフトで実現する．
逆の場合 (upscaling) は下図に示す様に，変換前の値が中央値以下の場合は左ビットシフトで，
中央値を超える場合は左ビットシフトし，その後に変換前の値の MSB を省いたビットパタンを繰り返す．

{: align="center"}
![Fig2](figs/Fig2.png)  
{: align="center"}
図 2: Min-Center-Max Scaling における upscaling の例. [2] より引用．
{: align="left"}

この結果，変換前後の値の対応関係は，最小値から中央値までは線形，中央値を超える場合は線形とはならず，
かつ中央値以下の場合と比較して分解能が低下する．

**Zero-Extension Scaling**  
Zero-Extension Scaling は単純にビットシフト演算によって変換前後の最小値と中央値を対応付ける．
結果として，変換前後の値の対応関係は線形となる．但し，長い bit 長の値の最大値付近は使用されない

### 6.2 正規化された値の中央値の問題

VST 3 のホストは，MIDI メッセージを受信し，プラグインにイベントかパラメータとして入力する際に，
メッセージに含まれる整数値を，0 から 1 の範囲に正規化された 32bit か 64bit の浮動小数点形式に変換する．
ここで，MIDI 1.0 と MIDI 2.0 では正規化された中央値が異なる問題が発生する．
NoteOn/Off velocityを例として，正規化された 7bit と 16bit の整数値の中央値を以下に示す．

{: align="center"}
$$\frac{64}{127} = 0.5039370...$$

{: align="center"}
$$\frac{32,768}{65,535} = 0.5000076...$$
{: align="left"}

MIDI 1.0 と 2.0 のプロトコル変換規定の考え方に基づけば，これらの中央値は一致しなければならない．
しかし，上記の正規化された中央値は異なる．
VST 3 プラグインには，入力された値が MIDI 1.0, MIDI 2.0 の何れのメッセージとして受信した値なのかを知る方法は無い．
同様に，出力する値が MIDI 1.0, MIDI 2.0 の何れのメッセージとして送信されるのかを知る方法も無い．

この状況において，値の正規化に関して，以下の 2つのアプローチが考えられる．
* 後方互換性のために，MIDI 2.0 メッセージに含まれる整数値を正規化する際に補正を加え，MIDI 1.0 の中央値と一致させる．
この結果，整数値と正規化された値の関係は非線形となる．
* MIDI 1.0，2.0 のメッセージに含まれる整数値を各々正規化し，中央値の不一致を許容する．
この結果，MIDI 1.0 メッセージとして受信した値を MIDI 2.0 メッセージとして送信した場合，値に誤差が生じる．

Cubase 16 の現リリースでは前者のアプローチが採用されている．
例えば MIDI 1.0 の 7bit 整数値に対応する MIDI 2.0 の整数値は，正規化の際に中央値が 0.503937 (= 64 /127) に補正され，プラグインに入力される．
このため，プラグイン側は MIDI 2.0 メッセージからの入力であっても，中央値を 64 /127 (Pitchbend では 8,192 /16,383) とする値として処理する必要がある．
MIDI 2.0 に対応する大きな理由は，メッセージに含まれる値の分解能や線形性の利用にあるため，
多くのプラグインでは入力した値に逆補正を加える必要が生じると思われる．

### 6.3 Cubase 16 のMIDI 2.0 メッセージ送信における問題

プラグインからのイベント出力に基づいて VST 3 のホストが MIDI メッセージを送信する際に，受信の場合とは逆に，
ホストはイベントに含まれる正規化された浮動小数点形式の値を整数値に変換して MIDI メッセージを送信する．
その際に Cubase 16 では，送信先が MIDI 2.0 ポートの場合は，受信時と逆の補正を加えなければならない．
さもなければ，プラグインが入力イベントをそのまま出力した場合，送受信される MIDI 2.0 メッセージに含まれる値が異なる問題が発生する．

NoteOn とNoteOff の velocity，及び Poly Pressure/Aftertouch の pressure 0.5 とするイベントを出力し，MIDI 2.0 ポートに送信したところ，
各々が 0x8000，0x80000000 となる MIDI 2.0 メッセージが送信されたため，逆補正されて居ない事象を確認した．
また，Control Change，Pitch Bend，Channel Pressure に関しては，LegacyMIDICCOut によりイベントとして出力し，
MIDI 2.0 ポートに送信したところ，同様に逆補正されて居ない事象を確認した．

以上の問題は筆者によって Steinberg VST 3 Developer Forum に提起されている [5]．

## 参考文献

[1] The MIDI Association and AMEI, "Universal MIDI Packet (UMP) Format and MIDI 2.0 Protocol, With MIDI 1.0 Protocol in UMP Format," MIDI Association Document: M2-104-UM, Document Version 1.1.2, Nov. 2023.  
[2] The MIDI Association and AMEI, "MIDI 2.0 Bit Scaling and Resolution," MIDI Association Document: M2-115-U, Document Version 1.0.2, Dec. 2023.  
[3] The MIDI Manufacturers Association, "MIDI 1.0 Detailed Specification," Document Version 4.2.1, Feb. 1996.  
[4] Steinberg Media Technologies GmbH "VST 3 SDK Technical Documentation," Steinberg Plug-in Interfaces Documentation, 2026.  
[5] https://forums.steinberg.net/t/questions-regarding-midi-2-0-support-in-cubase-16/1047449

