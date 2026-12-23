ENG-001 TESTED локально: распакованные файлы, web/index.html совпадает с Racing_Night.html.
ENG-002 BLOCKED нет emcc и подтверждённого исходника tick. Восстановить ABI, заменить прямые смещения памяти экспортами и сравнить траектории. build.py пакует старый WASM, не компилирует его.
ENG-003 IMPLEMENTED только упаковка, проверка и ручной prerelease, без запуска Actions.
ENG-004 TESTED python build.py && python test.py, Chromium offline set_content, 14 км/ч, пауза, продолжение и смена качества. C++20 синтаксис main.cpp проверен.
ENG-005, PHY, CAM, TRK, GLY, LGT, REF, ENV, OPT NOT STARTED в этом проходе.
UI IN PROGRESS пауза P, настройки, ручной тормоз (бит Space), панель, ограничитель кадров. Хранение зависит от разрешений браузера.
QA IN PROGRESS нет проверки file://, телефона, GPU и нагрузочных тестов.
REL-001 BLOCKED GitHub недоступен.
QA IN PROGRESS: metrics.js, FPS и p50/95/99 обоих циклов. Chromium file:// ERR_BLOCKED_BY_ADMINISTRATOR. ENG-002 следующий. Локальный bundle не синхронизирован с GitHub.

DriveHTML main: ENG-001 TESTED: 461cafb импортировал 19 файлов. ENG-003/004 IN PROGRESS: проверка file:// и упаковка HTML в Actions. ENG-002: сборка C++ в WASM пока не восстановлена.
