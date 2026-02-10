set PROGRAM="%~1"

rem -- корректность аргументов командной строки --
rem нет аргументов командной строки, ожидается оповещение и вывод подсказки
%PROGRAM% > %TEMP%\unknown-input-output.txt
if NOT ERRORLEVEL 1 goto err
fc.exe %TEMP%\unknown-input-output.txt unknown-input-output.txt
if ERRORLEVEL 1 goto err

rem указан неверный ключ, ожидается оповещение и вывод подсказки
%PROGRAM% -m > %TEMP%\unknown-input-output.txt
if NOT ERRORLEVEL 1 goto err
fc.exe %TEMP%\unknown-input-output.txt unknown-input-output.txt
if ERRORLEVEL 1 goto err

rem указано большее количество аргументов, ожидается оповещение и вывод подсказки
%PROGRAM% 1.txt -t -h > %TEMP%\unknown-input-output.txt
if NOT ERRORLEVEL 1 goto err
fc.exe %TEMP%\unknown-input-output.txt unknown-input-output.txt
if ERRORLEVEL 1 goto err

rem подсказка
%PROGRAM% -h > %TEMP%\help-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\help-output.txt help-output.txt
if ERRORLEVEL 1 goto err

rem -- корректность входного файла --
rem несуществующий файл, ожидается оповещение и выход с ошибкой
%PROGRAM% no-exist-input-file.txt > %TEMP%\no-exist-input-file-output.txt
if NOT ERRORLEVEL 1 goto err
fc.exe %TEMP%\no-exist-input-file-output.txt no-exist-input-file-output.txt
if ERRORLEVEL 1 goto err

rem пустой файл, ожидается оповещение и выход с ошибкой
%PROGRAM% empty.txt > %TEMP%\empty-output.txt
if NOT ERRORLEVEL 1 goto err
fc.exe %TEMP%\empty-output.txt empty-output.txt
if ERRORLEVEL 1 goto err

rem в файле указан невалидный размер матрицы, ожидается оповещение и выход с ошибкой
%PROGRAM% invalid-matrix-size.txt > %TEMP%\invalid-matrix-size-output.txt
if NOT ERRORLEVEL 1 goto err
fc.exe %TEMP%\invalid-matrix-size-output.txt invalid-matrix-size-output.txt
if ERRORLEVEL 1 goto err

rem в файле недостаточно строк, ожидается оповещение и выход с ошибкой
%PROGRAM% not-enough-row.txt > %TEMP%\not-enough-row-output.txt
if NOT ERRORLEVEL 1 goto err
fc.exe %TEMP%\not-enough-row-output.txt not-enough-row-output.txt
if ERRORLEVEL 1 goto err

rem в строке матрицы недостаточно элементов, ожидается оповещение и выход с ошибкой
%PROGRAM% not-enough-elements-in-row.txt > %TEMP%\not-enough-elements-in-row-output.txt
if NOT ERRORLEVEL 1 goto err
fc.exe %TEMP%\not-enough-elements-in-row-output.txt not-enough-elements-in-row-output.txt
if ERRORLEVEL 1 goto err

rem в строке матрицы некорректный элемент, ожидается оповещение и выход с ошибкой
%PROGRAM% exist-invalid-element.txt > %TEMP%\exist-invalid-element-output.txt
if NOT ERRORLEVEL 1 goto err
fc.exe %TEMP%\exist-invalid-element-output.txt exist-invalid-element-output.txt
if ERRORLEVEL 1 goto err

rem -- корректность алгоритма --
rem одна вершина, цикла не существует, ожидается оповещение и успешный выход
%PROGRAM% one-vertice.txt > %TEMP%\one-vertice-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\one-vertice-output.txt one-vertice-output.txt
if ERRORLEVEL 1 goto err

rem поиск по двум вершинам в неориентированном графе, цикла не существует
rem ожидается оповещение и успешный выход
%PROGRAM% two-vertices-in-undirected.txt > %TEMP%\two-vertices-in-undirected-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\two-vertices-in-undirected-output.txt two-vertices-in-undirected-output.txt
if ERRORLEVEL 1 goto err

rem поиск по двум вершинам в ориентированном графе, цикл существует
rem ожидается вывод стоимости и пути единственного цикла
%PROGRAM% two-vertices-in-directed.txt > %TEMP%\two-vertices-in-directed-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\two-vertices-in-directed-output.txt two-vertices-in-directed-output.txt
if ERRORLEVEL 1 goto err

rem полный граф из 3 вершин, 1 цикл
rem ожидается вывод стоимости и пути единственного цикла
%PROGRAM% min-vertices-full-graph.txt > %TEMP%\min-vertices-full-graph-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\min-vertices-full-graph-output.txt min-vertices-full-graph-output.txt
if ERRORLEVEL 1 goto err

rem полный граф из 4 вершин с эквивалентными циклами
rem ожидается вывод первого пути и его стоимости
%PROGRAM% equivalent.txt > %TEMP%\equivalent-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\equivalent-output.txt equivalent-output.txt
if ERRORLEVEL 1 goto err

rem граф с наличием оптимального цикла
rem ожидается вывод пути минимальной стоимости
%PROGRAM% more-one-cycle.txt > %TEMP%\more-one-cycle-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\more-one-cycle-output.txt more-one-cycle-output.txt
if ERRORLEVEL 1 goto err

rem неполный граф с единственным циклом
rem проверка обработки отсутствия ребер
rem ожидается вывод стоимости и пути единственного цикла
%PROGRAM% not-full-with-cycle.txt > %TEMP%\not-full-with-cycle-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\not-full-with-cycle-output.txt not-full-with-cycle-output.txt
if ERRORLEVEL 1 goto err

rem граф без циклов
rem ожидается оповещение об отсутствии цикла
%PROGRAM% without-cycle.txt > %TEMP%\without-cycle-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\without-cycle-output.txt without-cycle-output.txt
if ERRORLEVEL 1 goto err

rem два компонента связности, один из них с циклом
rem ожидается оповещение об отсутствии цикла
%PROGRAM% two-components.txt > %TEMP%\two-components-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\two-components-output.txt two-components-output.txt
if ERRORLEVEL 1 goto err

rem 15 вершин в графе 
rem ожидается вывод предуперждения о необходимости выбора другого алгоритма
%PROGRAM% more-then-12-vertices.txt > %TEMP%\more-then-12-vertices-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\more-then-12-vertices-output.txt more-then-12-vertices-output.txt
if ERRORLEVEL 1 goto err

rem ориентированный граф с оптимальным циклом
%PROGRAM% directed-with-optimal.txt > %TEMP%\directed-with-optimal-output.txt
if ERRORLEVEL 1 goto err
fc.exe %TEMP%\directed-with-optimal-output.txt directed-with-optimal-output.txt 
if ERRORLEVEL 1 goto err

echo Program testing succeeded
exit 0

:err
echo Program testing failed
exit 1