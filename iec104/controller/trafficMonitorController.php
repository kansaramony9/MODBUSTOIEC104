<?php
require_once 'controller/db_connection.php';

include_once "model/Modbus_str.php";
include_once "model/modelConfigModel.php";

define("HOME_USER_PATH", "/home/" . get_current_user() . "/");

class TrafficMonitorController
{

    public $modbusModel;
    public $modelConfigModel;

    public $parameterList;
    

    public function __construct()
    {
        $this->modbusModel = new Modbus_str();
        $this->modelConfigModel = new modelConfigModel();

        $this->parameterList = $this->modelConfigModel->parameter_name->getAllParameters();
    }
    public function getSlaveIds(){
        $modelId = $_POST["model_details_id"];
        $list = array();

        if($modelId){
            $result = $this->modbusModel->getListByModelId($modelId); //returns modbus and iec104 array

            foreach ($result as $rowid => $value) {
                $list[$value["sid"]] =  $value["sid"];
            }
        }

        return $list;
    }
    public function getModbusStr()
    {
        $list = array();

        $slaveId = $_POST["sid"];
        $modbusStrList = $this->modbusModel->getListBySlaveId($slaveId);

        foreach ($modbusStrList as $rowid => $modbusStr) {
            $modelModbus = $this->modelConfigModel->model_modbus->getDeviceInfo($modbusStr["model_modbus_id"]);
            if($modelModbus){
                $startAdd = $modelModbus["sadd"];
                $points = $modelModbus["points"];
                $endAdd = $startAdd+$points;
            
                $bindedList = explode(",",$modelModbus["parameter_type"]);
                $parameterList = $this->modelConfigModel->parameter_name->getNameFromList($bindedList);    
                $list[$rowid] = ["rowid" => $rowid,"sadd" => $startAdd,"len" => $points,"parameter_list" => $parameterList  ];


                // foreach ($parameterList as $id => $parameterName) {
                //     $list[$rowid] = ["rowid" => $rowid,"object_address" => $startAdd,"parameter_name" => $parameterName, "value" => 0  ];

                //     if($startAdd != $endAdd){
                //         $startAdd++;
                //     }

                // }
                
            }
        }
        


        return $list;
    }
    public function getDataFromTxt()
    {

        try {
            $id = $_POST["id"];
//            $path = "/var/www/html/iec104_v2/db/root/" . $id . ".txt";
            $path = constant("HOME_USER_PATH") . "data_text/" . $id . ".txt";

            $contents = file_get_contents($path); //set path to where data files (.txt) is saved
            if (empty($contents)) {
                throw new Exception($path . " file not found.");
            }
        } catch (Exception $e) {
            return "Error! " . $e->getMessage();
        }
        return $contents;
    }
}
