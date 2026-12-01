
# MariaDB UDP Sender

This repository contains a User-Defined Function (UDF)
for MariaDB. The UDF takes a string as input and sends it to a UDP port,
returning the number of characters send or a (negative) error code.

## Description

- `send_udp_udf.c`: The C source file for the UDF.
- `Makefile`: The makefile to compile the UDF into a shared library.
- `send_udp_udf.sql`: The SQL script to create the UDF in MariaDB.
- `udp_listener.c`: The C source file for a UDP listener

## Instructions to Compile and Use the UDF

### Prerequisites

- MariaDB installed and running.
- libmariadb-dev installed.
- GCC compiler and Make utility installed.

### Step 1: Compile the UDF

1. **Create the Shared Library:**
   Place `send_udp_udf.c`, `udp_listener.c`, `Makefile`, and `send_udp_udf.sql` in the same directory. Run the following command to compile the UDF:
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
   CREATE FUNCTION send_udp RETURNS INT SONAME 'send_udp_udf.so';
   ```

### Step 3: Test the UDF

1. **Start the UDP listener:**
   In a terminal start the udp listener:
   ```sh
   ./udp_listener 9876 
   ```
2. **Call the UDF:**
   ```sql
   SELECT send_udp('Hello, World!\r\n');
   ```
   This should return 15 if the UDF is functioning correctly. The terminal
   should show:
   ```sh
   Hello, world!
   ```

### Step 4: Use the UDF

1. **Create a table:**
   ```sql
   CREATE TABLE `colors` (
      `color_id` int(11) NOT NULL AUTO_INCREMENT,
      `name` varchar(20) NOT NULL,
      PRIMARY KEY (`color_id`),
   ) ENGINE=InnoDB AUTO_INCREMENT=1 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci
   ```
2. **Create a trigger:**
   ```sql
   DELIMITER //
   CREATE TRIGGER `color_after_insert` AFTER INSERT ON `colors`
   FOR EACH ROW BEGIN
      SET @dummy = send_udp(concat('New color: ', NEW.name));
   END
   //
   DELIMITER ;
   ```
3. **Start the UDP listener:**
   ```sh
   ./udp_listener 9876 
   ```
4. **Fire the trigger:**
   ```sql
   INSERT INTO `colors` (`name`) VALUES ('red');
   ```
   The udp listener should display:
   ```sh
   New color: red
   ```

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
