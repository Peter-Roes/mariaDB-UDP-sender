
# MariaDB UDF Example

This repository contains an example of a C User-Defined Function (UDF)
for MariaDB. The UDF takes a string as input and sends it to a UDP port,
returning the number of characters send or a (negative) error code.

## Description

- `send_udp_udf.c`: The C source file for the UDF.
- `Makefile`: The makefile to compile the UDF into a shared library.
- `send_udp_udf.sql`: The SQL script to create the UDF in MariaDB.

## Instructions to Compile and Use the UDF

### Prerequisites

- MariaDB installed and running.
- libmariadb-dev installed.
- GCC compiler and Make utility installed.

### Step 1: Compile the UDF

1. **Create the Shared Library:**
   Place `send_udp_udf.c`, `Makefile`, and `send_udp_udf.sql` in the same directory. Run the following command to compile the UDF:
   ```sh
   make
   sudo make install
   ```

### Step 2: Load the UDF in MariaDB

1. **Connect to MariaDB Database:**
   Use `mysql` or another MariaDB client to connect to your database.

2. **Create the UDF:**
   Execute the following SQL command to create the UDF:
   ```sql
   CREATE FUNCTION send_udp_udf RETURNS INT SONAME 'send_udp_udf.so';
   ```

### Step 3: Test the UDF

1. **Test the UDF:**
   In a termal start an udp listener, e.g.
   ```sh
      nc -ulp 9876 
   ```
   Verify that your UDF is working by calling the function in SQL. Run:
   ```sql
   SELECT send_udp_udf('Hello, World!\r\n');
   ```
   This should return 15 if the UDF is functioning correctly. The termal
   should show:
   ```sh
      Hello, world!
   ```
   
   Note that every nc invocation will only receive one connection, and
   therefore one message.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
