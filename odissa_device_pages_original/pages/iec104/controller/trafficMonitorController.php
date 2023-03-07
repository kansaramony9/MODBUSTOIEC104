<?php
require_once 'controller/db_connection.php';

include_once "model/Modbus_str.php";
include_once "model/Di_data.php";
include_once "model/Map.php";
define("HOME_USER_PATH", "/home/" . get_current_user() . "/");

class TrafficMonitorController
{

    public $modbusModel;
    public $iec104MapModel;

    public function __construct()
    {

        $this->modbusModel = new di_str();
        $this->iec104MapModel = new Map();

    }
    public function getAllMappingDetails()
    {
        $modbusDeviceList = $this->modbusModel->getAllModbusDevice();
        $iec104MappingList = $this->iec104MapModel->getAllMappedList();
        return array("Modbus_Table" => $modbusDeviceList, "IEC104_Table" => $iec104MappingList);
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
