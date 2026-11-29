# PERF-1 화면 미러

FM-1과 GUITION ESP32-4848S040C_I를 각각 Mac에 USB로 연결합니다. Mac이 공식 PERF-1 v1.1.0의 읽기 전용 MIDI 상태를 전달하고 ESP32가 원본 240×240 화면을 가로, 세로 두 배로 확대합니다.

ESP32에서 공식 `ui.c`, `viz.c`, `gfx.c`와 해당 버전의 글꼴 비트맵을 실행합니다. 패널 드라이버가 원본의 RGB565 바이트 순서를 변환합니다. 화면 전송에 사용하는 데이터는 페이지 번호, 파라미터, 곡과 설정 레코드, MIDI 이벤트입니다.

## 화면이 따라가는 범위

- 40개 기본 페이지의 전환, 곡, 장르, 테마, 노브의 일반 파라미터는 본체에서 읽습니다. 저장한 패턴, 스텝, 세트 리스트와 DX7 음색 이름도 본체에서 읽습니다.
- 재생 구간과 스텝의 단서는 PERF-1의 두 번째 진단 메시지에서 얻습니다. 스텝은 MIDI 클록으로 진행시키고, 클록이 없으면 최근 진단 시점과 템포로 보간합니다. 코드와 파트별 미터는 실제 MIDI 노트와 세기로 추정합니다. MIDI 출력을 끈 경우 받을 수 있는 연주 정보가 줄어듭니다.
- FX 노브의 CC가 나오거나 한 이펙트에 속하는 설정이 저장되면 해당 FX 화면을 잠시 표시합니다. 노브 확대는 해당 파라미터의 변경과 본체의 확대 설정을 사용합니다. 화면 보호기는 본체가 시각화 페이지로 바뀐 시점과 저장된 대기 시간을 함께 사용합니다.
- USB에 흔적을 남기지 않는 FX 메뉴 열기, 도움말 버튼 누르고 있기, 커서 이동은 정확히 식별할 수 없습니다. 랜덤 시드, 트랙 코드, 시각화 애니메이션의 위상과 정확한 오디오 레벨도 본체와 다를 수 있습니다. 트랙 코드를 기록할 때는 본체의 CODE 화면을 사용하세요.

## 실행

```sh
python3 -m pip install -r requirements.txt
python3 bridge.py
```

기본값은 MIDI 장치 `HYP-1 FM-1`, ESP32 포트 `/dev/cu.wchusbserial10`입니다. 다른 포트는 `--port`와 `--midi`로 지정합니다.

## 빌드와 검증

Arduino CLI, ESP32 Arduino core 3.3.3, Arduino_GFX 1.6.5를 사용합니다.

```sh
ARDUINO_DATA=/path/to/arduino/data ./build.sh
tools/check.sh
python3 bridge.py --test
```

`tools/check.sh`는 Mac에서 40개 기본 페이지, FX 뱅크 4개, FX 편집 화면 41개, 시각화 선택값 10개, 도움말 14개, Shift, Mix, 노브 확대 4개, Remote 상태 2개, 부팅 카드 2개, 화면 보호기까지 총 120개 상태를 공식 호스트 시뮬레이터의 기준 프레임과 비교합니다. `--test`는 같은 상태를 USB로 ESP32에 보내 실제 보드에서 그린 각 프레임의 RGB565 해시를 비교합니다. 테스트가 끝나면 `python3 bridge.py`로 실시간 연결을 시작합니다.

기준값을 다시 만들려면 PERF-1 v1.1.0 소스에서 `host/build_host.sh`로 공식 글꼴을 생성하고 여기서 `tools/check.sh /path/to/PERF-1-1.1.0`을 실행합니다. 고정된 상태의 렌더링 일치와 실제 연주 중의 상태 추정 정확도는 별도로 확인합니다.

[공식 PERF-1 v1.1.0 소스](https://github.com/deamonSLINKY/PERF-1/tree/v1.1.0)

## 480×480 화면 저장

브리지를 종료한 뒤 `python3 tools/export_screens.py screens.zip`을 실행합니다. 추가로 Pillow가 필요합니다. ESP32 LCD에 표시된 120개 검증 상태를 읽어 각 2×2 픽셀과 원본 체크섬을 확인하고 이름별 PNG로 저장합니다. 저장 후 `python3 bridge.py`로 연주 화면에 다시 연결합니다.
