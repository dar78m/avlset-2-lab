## Автоматические E2E-тесты

Базовая проверка выбранного уровня:
```bash
python3 run_tests.py --level 4
python3 run_tests.py --level 6
python3 run_tests.py --level 8
python3 run_tests.py --level 9
python3 run_tests.py --level 10
```

Добавить стресс-тесты:
```bash
python3 run_tests.py --level 8 --stress
python3 run_tests.py --level 10 --stress
```

Запустить тесты с санитайзерами:
```bash
python3 run_tests.py --level 8 --sanitize
python3 run_tests.py --level 10 --sanitize --stress
```

Скрипт для каждого теста выводит `[ OK ]`, `[FAIL]` или `[TIME]`, время выполнения и, при ошибке, её причину. При неправильном ответе указывает первую несовпадающую строку, ожидаемое и фактическое значения. При аварийном завершении печатает начало сообщения об ошибке.


# Пример диагностики:

```text
[FAIL] L8_example (0.012 с): строка ответа 5: expected='3', actual='4'
[TIME] L8_stress_example: превышен лимит 12 с
```
Это иллюстрация формата сообщений, а не названия обязательных тестов.

По умолчанию лимит составляет **3 секунды на обычный тест** и **12 секунд на стресс-тест**. В режиме `--sanitize` оба лимита увеличиваются втрое. Для более медленного компьютера можно задать свои значения:
```bash
python3 run_tests.py --level 10 --stress --timeout 5 --stress-timeout 30
```

Для запуска уже собранного файла без повторной компиляции:
```bash
python3 run_tests.py --level 8 --no-build
```
Не используйте `--no-build` для проверки санитайзеров, если предварительно не выполнили `make sanitize`.


## 5. Как разобраться с ошибкой
Если тест не прошёл, найдите его входной файл в `tests/` и запустите программу отдельно:
```bash
make debug
./avlset < tests/ИМЯ_ТЕСТА.in
```

Для сравнения с ожидаемым ответом:
```bash
./avlset < tests/ИМЯ_ТЕСТА.in > actual.txt
diff -u tests/ИМЯ_ТЕСТА.expected actual.txt
```
Здесь `ИМЯ_ТЕСТА` — имя, которое вывел тестовый скрипт (без расширения). Файл `actual.txt` создаётся только для локальной диагностики.

При ошибках памяти соберите программу с санитайзерами и повторите проблемный тест:
```bash
make sanitize
./avlset < tests/ИМЯ_ТЕСТА.in
```

-------------------------------------------------------------------------------------

```bash
python3 run_tests.py --level 4
python3 run_tests.py --level 8 --stress
python3 run_tests.py --level 10 --stress
python3 run_tests.py --level 10 --sanitize
python3 run_tests.py --level 10 --sanitize --stress
```

# `stress`-тесты содержат десятки тысяч команд, включая монотонные вставки, запросы рангов, сумм и массовое удаление диапазонов. Тесты на `DELETE_RANGE` **не заменяют** проверку требуемого алгоритма split/join.

# Если программа аварийно завершается, скрипт печатает первые 1200 символов stderr. Для полного отчёта санитайзера запустите проблемный вход вручную:
```bash
make sanitize
./avlset < tests/L10_bulk_delete.in
```
----------------------------mine---------------

# Базовые тесты (уровень 4)
python3 run_tests.py --level 4

# Тесты с большими данными (уровень 8)
python3 run_tests.py --level 8 --stress

# Тесты на утечки памяти (уровень 10)
python3 run_tests.py --level 10 --sanitize

# Если программа упала — запустить вручную с санитайзером
make sanitize
./avlset < tests/L10_bulk_delete.in