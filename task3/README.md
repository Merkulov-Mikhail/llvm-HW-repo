# Задание 3. Raytracer в LLVM Interpreter

`ir_to_cpp.py` преобразует `../task1/IR/raytracing-opt.ll` в
`app_ir_gen.cpp`. Сгенерированный C++ строит модуль через `IRBuilder`.
`runner.cpp` проверяет модуль и запускает его через LLVM Interpreter с выводом в SDL2.

## Сборка и запуск

```sh
cd task3
make
make run
make -s ir
```

## Регенерация C++

```sh
python3 -m venv build/venv
build/venv/bin/python -m pip install -r requirements.txt
make regenerate PYTHON=build/venv/bin/python
```
