set datafile separator ","
set terminal pngcairo size 900,600
set output "benchmark.png"
set title "Сравнение сортировок"
set xlabel "Количество элементов"
set ylabel "Время, секунды"
set grid
set key left top
plot "benchmark.csv" using 1:2 with linespoints title "Сортировка вставками", \
     "benchmark.csv" using 1:3 with linespoints title "Сортировка слиянием"
