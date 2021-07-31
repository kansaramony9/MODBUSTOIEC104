<?php

include_once "model/Model_details.php";
include_once "model/Model_modbus.php";
include_once "model/Parameter_name.php";

require_once 'controller/db_connection.php';

class modelConfigModel
{
    public $db;

    public $model_details;
    public $model_modbus;
    public $parameter_name;

    public function __construct()
    {
        $this->db = new MyDB_IEC104();
        $this->model_details = new Model_details();
        $this->model_modbus = new Model_modbus();
        $this->parameter_name = new Parameter_name();


        
    }



 

}
