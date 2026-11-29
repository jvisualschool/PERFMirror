# PERF-1 화면 미러 실험

FM-1과 GUITION ESP32-4848S040C_I를 각각 Mac에 USB로 연결합니다. Mac은 PERF-1 v1.1.0의 상태, 파라미터, 연주 노트를 ESP32에 전달합니다. ESP32가 HOME과 PERFORM을 480×480 화면에 직접 그립니다.

- HOME에서 템포, 장르, 음계, 음색, 네 노브 값과 연주 흐름을 봅니다.
- HOME을 다시 눌러 PERFORM으로 전환합니다. 킥, 하이햇, 스네어, 퍼커션과 네 악기 파트의 MIDI 노트 세기를 표시합니다.
- 다른 페이지를 열면 마지막으로 표시한 화면을 유지합니다. PERF-1의 기본 MIDI 출력을 켜면 노트와 클록을 볼 수 있습니다.
- PERFORM의 FX와 Mood는 현재 펌웨어가 보내는 상태에 포함되지 않아 빈 값으로 표시합니다.

```sh
python3 -m pip install mido python-rtmidi pyserial
python3 bridge.py
python3 bridge.py --test
```

`--test`는 FM-1 연결 없이 ESP32 화면의 두 전환을 확인합니다. 빌드에는 Arduino CLI, ESP32 Arduino core 3.3.3, Arduino_GFX 1.6.5가 필요합니다.

```sh
ARDUINO_DATA=/path/to/.arduino/data ./build.sh
```

화면 구성과 음색 이름은 [PERF-1 v1.1.0](https://github.com/deamonSLINKY/PERF-1/tree/v1.1.0)을 참고했습니다.
