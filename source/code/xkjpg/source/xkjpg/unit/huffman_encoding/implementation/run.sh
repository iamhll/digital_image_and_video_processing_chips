g++ -I.. -I../../ -I../../../common -I../../../top/configuration -I../../../kernel/fetcher -I../../../kernel/dumper -c jpg_h_c_init.cpp -o jpg_h_c_init.o
ar rcs ../libjpghcini.a jpg_h_c_init.o
g++ -I.. -I../../ -I../../../common -I../../../top/configuration -I../../../kernel/fetcher -I../../../kernel/dumper -c jpg_h_c_pre.cpp -o jpg_h_c_pre.o
ar rcs ../libjpghcpre.a jpg_h_c_pre.o
g++ -I.. -I../../ -I../../../common -I../../../top/configuration -I../../../kernel/fetcher -I../../../kernel/dumper -c jpg_h_c_enc.cpp -o jpg_h_c_enc.o
ar rcs ../libjpghcenc.a jpg_h_c_enc.o
