# Получение и установка SPONGE VOX VST3 на Windows 11

## Автоматическая сборка через GitHub Actions
1. Создай/открой свой GitHub-репозиторий и загрузи туда содержимое этого проекта.
2. Убедись, что файл `.github/workflows/build-windows.yml` тоже загружен.
3. Открой вкладку **Actions** в репозитории.
4. Выбери **Build SPONGE VOX VST3 (Windows)** и нажми **Run workflow** (или дождись сборки после push).
5. Открой завершённый запуск workflow и скачай artifact `SPONGE-VOX-VST3-Windows-x64`.
6. Распакуй архив. Внутри будет папка `SPONGE VOX.vst3` (или VST3 bundle).

## Установка в FL Studio
1. Скопируй папку `SPONGE VOX.vst3` в:
   `C:\\Program Files\\Common Files\\VST3\\`
2. В FL Studio открой **Options → Manage plugins**.
3. Нажми **Find installed plugins / Start scan**.
4. Найди `SPONGE VOX` в списке эффектов и добавь его на Mixer Insert.

## Примечание о функциях
В этой сборке реально обрабатываются input/output gain, low cut, compression, saturation, delay и reverb.
Pitch/Tune и Width пока отображаются в интерфейсе и пресетах, но ещё не являются полноценными алгоритмами. Настройки пресетов — авторские стартовые точки, не копирование/клонирование голосов артистов.
