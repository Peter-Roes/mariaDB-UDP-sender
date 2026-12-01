
LIBDIR=/usr/lib/mysql/plugin

send_udp_udf.so: send_udp_udf.o
	gcc -shared -o send_udp_udf.so send_udp_udf.o

send_udp_udf.o: send_udp_udf.c
	gcc -fPIC -I/usr/include/mysql -c send_udp_udf.c

install: send_udp_udf.so
	cp send_udp_udf.so $(LIBDIR)

clean:
	rm -f send_udp_udf.o send_udp_udf.so
