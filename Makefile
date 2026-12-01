
LIBDIR=/usr/lib/mysql/plugin

ALL: send_udp_udf.so udp_listener

send_udp_udf.so: send_udp_udf.o
	gcc -shared -o send_udp_udf.so send_udp_udf.o

send_udp_udf.o: send_udp_udf.c
	gcc -fPIC -I/usr/include/mysql -c send_udp_udf.c

udp_listener: udp_listener.c
	gcc -o udp_listener udp_listener.c

install: send_udp_udf.so
	cp send_udp_udf.so $(LIBDIR)

clean:
	rm -f send_udp_udf.o send_udp_udf.so udp_listener
