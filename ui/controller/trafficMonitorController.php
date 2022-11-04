<?php
require_once 'controller/db_connection.php';

include_once "model/Modbus_str.php";
include_once "model/Map.php";
define("HOME_USER_PATH", "/home/" . get_current_user() . "/");

class TrafficMonitorController
{

    public $modbusModel;
    public $iec104MapModel;

    public function __construct()
    {

        $this->modbusModel = new Modbus_str();
        $this->iec104MapModel = new Map();
    }
    public function getAllMappingDetails()
    {
        $modbusDeviceList = $this->modbusModel->getAllModbusDevice();
        $iec104MappingList = $this->iec104MapModel->getAllListByRowid();
        return array("Modbus_Table" => $modbusDeviceList, "IEC104_Table" => $iec104MappingList);
    }

    public function getAllDeviceList(){
        $allDevice = [];
        $modbusDeviceList = $this->modbusModel->getAllModbusDevice();
        foreach ($modbusDeviceList as $key => $value) {
            $allDevice[$key] = $key."-".$value["description"];
        }

        /* Getting AI/DI MApped Device */
        $iec104MappingList = $this->iec104MapModel->getAllMappedList();
        foreach ($iec104MappingList as $key => $value) {

            if(strpos($value["device"],'AI') !== false || strpos($value["device"],'DI') !== false){
                $allDevice[$value["device"]] = $value["device"]."-".$value["description"];;
            }
        }

        return $allDevice;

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

    public function getDataFromSharedMemory()
    {
	
        try {
            
            //            $path = "/var/www/html/iec104_v2/db/root/" . $id . ".txt";
            $output = shell_exec("/home/root/trafficMonitor");
		//echo $output."<br/>";
            $outputArr = explode("\n",$output);
		
            // $modArr = [];
            // $iec104Arr = [];
            $modStr = "";
            $iec104Str = "";
	
            foreach ($outputArr as $line) {
                if(empty($line)){
                    continue;
                }

                $lnArr = explode("=",trim($line));
                //print_r($lnArr );
        	    $modStr = $modStr.",".trim($lnArr[1]);

                if(array_key_exists(3,$lnArr)){
                    $iec104Str = $iec104Str .",".trim($lnArr[3]);
                }
		//echo "Modbus Str = ".$modStr."<br/>";
		//echo "IEC104 Str = ".$iec104Str."<br/>";
               // array_merge($modArr,explode(",",trim($lnArr[1])));
               // array_merge($iec104Arr,explode(",",trim($lnArr[3])));
	
		//print_r($modArr);
		//print_r($iec104Arr);
		//echo "=======================<br/>";
                // $finalOutput[trim($lnArr[0])] = [ explode(trim($lnArr[1]) ];
                // $finalOutput[trim($lnArr[2])] = [ trim($lnArr[3]) ];
            } // end of foreach

            $modStr = ltrim($modStr,",");
            $iec104Str = ltrim($iec104Str,",");

		//echo "Modbus Str = ".$modStr."<br/>";
		//echo "IEC104 Str = ".$iec104Str."<br/>";

            $finalOutput = ["ModbusData" => explode(",",trim($modStr)),"IEC104Data" => explode(",",trim($iec104Str))];
            if (empty($finalOutput)) {
                throw new Exception("Error getting data.");
            }

        } catch (Exception $e) {
            return "Error! " . $e->getMessage();
        }
        return $finalOutput;
    }

    public function getConnectionAndProgramState()
    {
	
        try {
            
         
            
            $output = shell_exec("/home/root/./connectionAndProgramStatus");
		//echo $output."<br/>";
            $outputArr = explode("\n",$output);
		
            // $modArr = [];
            // $iec104Arr = [];
            $modbusRowwiseState = [];
            $iec104ClientState = [];
            $programState = [];
	
            foreach ($outputArr as $line) {
                if(empty($line)){
                    continue;
                }
                

                $lnArr = explode("=",trim($line));
                if(is_numeric($lnArr[0])){
                    $modbusRowwiseState[$lnArr[0]]=intval(trim($lnArr[1]));
                    continue;
                }

                if(strpos($line,"Client") !== false)
                {
                    $iec104ClientState[$lnArr[0]]=intval(trim($lnArr[2]));
                    continue;
                }
                
                if(strpos(strtolower($line),"tcp") !== false)
                {
                    $programState["ModbusTCP"]=intval(trim($lnArr[1]));
                    continue;
                }
                
                if(strpos(strtolower($line),"serial") !== false)
                {
                    $programState["ModbusSerial"]=intval(trim($lnArr[1]));
                    continue;
                }
                
                if(strpos(strtolower($line),"digital") !== false)
                {
                    $programState["Digital"]=intval(trim($lnArr[1]));
                    continue;
                }

                if(strpos(strtolower($line),"iec104") !== false)
                {
                    $programState["IEC104Slave"]=intval(trim($lnArr[1]));
                    continue;
                }
            }

   

            $finalOutput = ["ModbusState" =>$modbusRowwiseState,"IEC104ClientConnection" => $iec104ClientState,"ProgramState" => $programState];

            if (empty($finalOutput)) {
                throw new Exception("Error getting data.");
            }

        } catch (Exception $e) {
            return "Error! " . $e->getMessage();
        }
        return $finalOutput;
    }
}
