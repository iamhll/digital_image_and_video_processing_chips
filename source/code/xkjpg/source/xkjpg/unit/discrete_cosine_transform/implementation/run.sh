g++ -I.. -I../../ -I../../../common -I../../../top/configuration -I../../../kernel/fetcher -I../../../kernel/dumper -c jpg_dct_ft.cpp -o jpg_dct_ft.o
ar rcs ../libjpgdctft.a jpg_dct_ft.o
g++ -I.. -I../../ -I../../../common -I../../../top/configuration -I../../../kernel/fetcher -I../../../kernel/dumper -c jpg_dct_bt.cpp -o jpg_dct_bt.o
ar rcs ../libjpgdctbt.a jpg_dct_bt.o
