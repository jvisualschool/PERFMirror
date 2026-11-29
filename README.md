# PERF-1 화면 미러 실험

FM-1과 GUITION ESP32-4848S040C_I를 각각 Mac에 USB로 연결합니다. Mac은 PERF-1 v1.1.0의 화면 번호, 파라미터, 연주 노트와 시계 신호를 ESP32에 전달합니다. ESP32가 40개 기본 페이지를 480×480 화면에 직접 그립니다.

- HOME과 PERFORM은 본체의 구성을 따라갑니다. 나머지 페이지는 본체의 페이지 이름과 노브 이름을 사용하고, 읽을 수 있는 상태를 페이지별 그래프로 표시합니다.
- 악기와 시퀀서 화면의 음표는 최근 실제 MIDI 연주를 나타냅니다. 퍼포먼스 막대에는 MIDI 노트 세기를 사용합니다.
- 세트 리스트는 본체가 플래시에 저장한 항목을 읽습니다.
- 현재 PERF-1은 FX 메뉴와 설정의 위치, 현재 코드 문자열, 일부 노브와 비주얼라이저 세부 상태를 USB로 보내지 않습니다. 확인할 수 없는 값은 `--`로 표시합니다.

```sh
python3 -m pip install mido python-rtmidi pyserial
python3 bridge.py
python3 bridge.py --test
```

`--test`는 FM-1 연결 없이 ESP32에서 40개 화면을 순회하고, 각 화면의 렌더링 결과가 서로 다른지 확인합니다. 빌드에는 Arduino CLI, ESP32 Arduino core 3.3.3, Arduino_GFX 1.6.5가 필요합니다.

```sh
ARDUINO_DATA=/path/to/.arduino/data ./build.sh
```

화면 구성과 음색 이름은 [PERF-1 v1.1.0](https://github.com/deamonSLINKY/PERF-1/tree/v1.1.0)을 참고했습니다.
