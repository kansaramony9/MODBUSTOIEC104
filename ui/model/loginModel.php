<?php

require_once 'controller/db_connection.php';

class LoginModel
{
    public $db;

    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }

    public function getPassword($uname)
    {

        $q1 = "SELECT password FROM users WHERE uname='" . $uname . "'";
        $re1 = $this->db->query($q1);
        $password = $re1->fetchArray(SQLITE3_ASSOC);
        if (!$password) {
            // echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return $password;
        }
    }

    public function updatePassword($uname, $newPassword)
    {
        $q1 = "Update users set `password` = '" . $newPassword . "' where uname='" . $uname . "'";
        $result = $this->db->query($q1);
        if (!$result) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return "success";
        }
    }
}
