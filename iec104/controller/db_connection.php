<?php
define("currentDirectory", getcwd() . "/");

//connection with database
/*    $con=mysqli_connect("localhost","root","123","iec104");
if (mysqli_connect_errno()) {
echo "Failed to connect to MySQL: " . mysqli_connect_error();
}*/

class MyDB_IEC104 extends SQLite3
{
    public function __construct()
    {
        $this->open(constant("currentDirectory") . '/db/iec104');
    }
}

class MyDB_MODBUS_MASTER extends SQLite3
{
    public function __construct()
    {
        $this->open(constant("currentDirectory") . '/modbus_master');
    }
}
class MyDBb_MODBUS_SLAVE extends SQLite3
{
    public function __construct()
    {
        $this->open(constant("currentDirectory") . '/modbus_slave');
    }
}
