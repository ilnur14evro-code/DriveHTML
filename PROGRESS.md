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

ENG-003/004 IN PROGRESS: run 51432460464 unsupported Ubuntu 26, pinned 24.04. PHY/CAM IN PROGRESS: control.js fixed 120 Hz steering and camera correction only. Original tick still variable, binary offsets unchanged. Offline Chromium set_content 12 km/h pause/resume quality OK; file scheme blocked locally. Next recover C++ tick and compare trajectory. Build via python build.py, tracked Racing.html remains baseline.

ENG-004 TESTED: offline Chromium file:// CI 51432976135. REL-001 IN PROGRESS: publish prerelease with checksum after tests via [preview] or manual dispatch. Final release pending.

PHY IN PROGRESS: ограничение dt, кэш представления памяти, коэффициенты фильтров. tests/steering.cjs проверяет коррекцию без WASM tick на 30–144 FPS. REL preview-51434154219 success. Следующий шаг: отделить интегратор движения от tick.

PHY partial: engine/vehicle.cpp compiled by clang wasm32, lateral four contact forces, yaw inertia, load shift. Original longitudinal tick retained. tests/steering.cjs superseded (unexpanded WASM token); tests/vehicle.cpp native. Check reverse speed sign, collision sync and combined forces next. Not full vehicle model.

PHY IN PROGRESS: CI 51436805150 passed previous vehicle. Four damped load responses, longitudinal transfer from observed acceleration, approximate friction budget, lateral tire curve and speed-dependent downforce. No road travel inputs yet. 3600 step regression and load checks added. Original tick still owns driveline/collisions. Next recover explicit signed velocity ABI.

PHY IN PROGRESS: integrated longitudinal wheel torque, automatic shifts, limited slip coupling, slip controls and combined grip. Legacy tick dt=0 unverified; verify lap gates, contact, reverse HUD and time. No build or Actions per owner. CCD, surface contact, stability assist and integration tests remain.

PHY IN PROGRESS: per-wheel wet grip and hill residuals based on legacy formulas, slope, switchable ABS/TCS/ESP (yaw moment), map bounds impulse. No build/CI by request. Object CCD and verification of browser terrain/ABI, lap counter remain.

PHY CCD IN PROGRESS: export legacy track.h objects at build; sweep three circles against trunks, lights and expanded building boxes. Disabled when spawn mismatch; spawn alone cannot prove world identity. No rotation sweep, building overlap recovery or runtime verification. No build/Actions requested.

PHY IN PROGRESS: rotational chord subdivision, initial overlap correction for one deepest contact per step. tests/sweep.cjs added but NOT RUN. No multi-contact solver, torque response or validated visual alignment. No build/CI.

Racing.md PHY-002/005/014 partial: pose interpolation, low-speed blend, offset impulses with limited friction. Not tested. Remaining displacement discarded on collision, multi-contact unresolved. Earlier JS mock needs contactImpulse. No build/CI.

Test pad: optional north-up Canvas with grid and turn circles. Flat dry surface, bypass sweep and boundaries. Mode switch resets pose. Legacy tick remains underneath; browser integration not tested.

Full preview checkpoint requested for dd7d0ada69aac9094985e12010845f12aad45492. Pending CI.
