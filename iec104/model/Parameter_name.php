<?php
require_once 'controller/db_connection.php';

class Parameter_name
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }
    public function getAllParameters()
    {
        $q3 = "select * from parameter_name";
        $re3 = $this->db->query($q3);

        $list = array();
        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            $list[$r3["id"]] = $r3["type"];

        }
        return $list;
    }

    public function getNameFromList($arr)
    {

        $str = implode(",",$arr);
        $q3 = "select * from parameter_name where id in (".$str.")";
        $re3 = $this->db->query($q3);

        $list = array();
        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            $list[] = $r3["type"];

        }
        return $list;
    }

}
