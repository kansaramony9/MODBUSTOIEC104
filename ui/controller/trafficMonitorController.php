<?php
require_once 'controller/db_connection.php';

include_once "model/Modbus_str.php";
include_once "model/Map.php";
include_once "model/Card.php";
include_once "model/Modbus_iec104_map.php";
define("HOME_USER_PATH", "/home/" . get_current_user() . "/");

class TrafficMonitorController
{

    public $modbusModel;
    public $cardModel;
    public $iec104MapModel;
    public $modbusiec104MapModel;

    public function __construct()
    {

        $this->modbusModel = new Modbus_str();
        $this->cardModel = new Card();
        $this->iec104MapModel = new Map();
        $this->modbusiec104MapModel = new Modbus_iec104_map();
    }
    public function getAllMappingDetails()
    {
        $modbusDeviceList = $this->modbusModel->getAllModbusDevice();
        $iec104MappingList = $this->iec104MapModel->getAllListByRowid();
        return array("Modbus_Table" => $modbusDeviceList, "IEC104_Table" => $iec104MappingList);
    }

    public function getMappingDetailsForGivenDevice($deviceName)
    {
        $finalOutput = [];
        if(strpos($deviceName,"DI") !== false){
            
            $diAddrList = [];
            if(strpos($deviceName,"|") !== false ){
                /* For double point */
                $diNames = explode('|',$deviceName);
                foreach ($diNames as $di) {
                    array_push($diAddrList,["input_name" => trim($di),"value" => 0]);
                }
                $finalOutput["DI_Table"] =  array_values($diAddrList);
                
            }else{
                /* For single point */
                array_push($diAddrList,["input_name" => $deviceName,"value" => 0]);
                $finalOutput["DI_Table"] =  array_values($diAddrList);

            }

            $iec104MappingDetails = $this->iec104MapModel->getAllMappingListByRowId($deviceName);

            $finalOutput["IEC104_Table"] = [["address" => $deviceName ,"object_address" => $iec104MappingDetails["object_address"],"value" => 0]];
        }else{
            $modbusAddrList = [];
            $iec104AddrList = [];

            /* Modbus Device details */
            $modbusDetails = $this->modbusModel->getDeviceInfo($deviceName);
            $modbusStartAddress = intval($modbusDetails["sadd"]);
            $modbusPoints = intval($modbusDetails["len"]);


            for ($i=$modbusStartAddress, $j=0; $i < $modbusStartAddress + $modbusPoints; $i++,  $j++) { 
                if($modbusDetails["data_format"] > 3 && ($j % 2 == 1)){
                    continue;
                }
                array_push($modbusAddrList,["rowid" => $modbusDetails["rowid"],"address" => $i,"value" => 0]);
            }
            $finalOutput["Modbus_Table"] =  array_values($modbusAddrList);
            
            
            /* IEC104 MApping */
            $mappingDetails = $this->iec104MapModel->getAllMappingListByRowId($deviceName);
            $prevObjAddr = 0;
            if($mappingDetails){
                $allMappingAddress = $this->modbusiec104MapModel->getModbusMappingByRowId($deviceName);
                
                foreach ($allMappingAddress as $key => $value) {
                    if($prevObjAddr === intval($value["object_address"])){
                        continue;
                    }
                    array_push($iec104AddrList,["address" => $value["modbus_addr"] + 1,"object_address" => $value["object_address"],"value" => 0]);
                    $prevObjAddr = intval($value["object_address"]);
                }
                
            }
            $finalOutput["IEC104_Table"] =  array_values($iec104AddrList);
        }
        return $finalOutput;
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

    
    public function getDeviceData($deviceName)
    {
	
        try {
            $command = "/home/root/./trafficMonitor ";

            if(strpos($deviceName,'DI') !== false){
                /* Here -d is for getting digital input details */
                $command .= "-d ";
                if(strpos($deviceName,'|')){
                    $diNames = explode('|',$deviceName);
                    $command .= trim($diNames[0])." ".trim($diNames[1]);
                }else{
                    $command .= trim($deviceName);
                }

                $output = shell_exec($command);
                $outputArr = explode("\n",$output);
                $didata = [];
                $iec104AddrValList = [];
                foreach ($outputArr as $line) {
                    if(empty($line)){
                        continue;
                    }
                    
                    /* Checking for double point di values */
                    if(strpos($deviceName,"|") !== false && strpos($line,trim($diNames[0])) !== false && strpos($line,trim($diNames[1])) !== false){
                        $lnArr = explode(",",trim($line));

                        foreach ($lnArr as $addrValue) {
    
                            $addrValueSplit = explode("=",trim($addrValue));
                            $didata[$addrValueSplit[0]] = intval($addrValueSplit[1]);
                        }

                        continue;
                    }

                    /* Checking for single di value only */
                    if(strpos($line,$diNames[0]) !== false && strpos($line,$diNames[1]) !== false){
                        $lnArr = explode(",",trim($line));

                        foreach ($lnArr as $addrValue) {
    
                            $addrValueSplit = explode("=",trim($addrValue));
                            $didata[$addrValueSplit[0]] = intval($addrValueSplit[1]);
                        }
                        continue;
                    }


                    /* IEc104 values */
                    if(strpos($line,"IEC104") !== false){
                        $lnArr = explode("=",trim($line));

                        foreach ($lnArr as $addrValue) {
    
                            $addrValueSplit = explode(":",trim($addrValue));
                            $iec104AddrValList[$addrValueSplit[0]] = intval($addrValueSplit[1]);
                        }
                        continue;
                    }
                    
                }
                $finalOutput = ["DIValues" =>$didata,"IEC104Values" => $iec104AddrValList];

            }else{
                /* For Modbus Device */
                $command .= "-r $deviceName";
                $output = shell_exec($command);
                $outputArr = explode("\n",$output);
                $modbusAddrValList = []; 
                $iec104AddrValList = []; 
                foreach ($outputArr as $line) {
                    if(empty($line)){
                        continue;
                    }
    
                    $lnArr = explode("=",trim($line));
                    
                    if(strpos($lnArr[0],"Modbus") !== false){

                        $addrValueArr =  explode(",",rtrim($lnArr[1],","));
    
                        foreach ($addrValueArr as $addrValue) {
    
                            $addrValueSplit = explode(":",trim($addrValue));
                            $modbusAddrValList[intval(trim($addrValueSplit[0]))] = trim($addrValueSplit[1]);

                        }

                        continue;
                    }

                    if(strpos($lnArr[0],"IEC104") !== false){

                        $addrValueArr =  explode(",",rtrim($lnArr[1],","));
    
                        foreach ($addrValueArr as $addrValue) {
    
                            $addrValueSplit = explode(":",trim($addrValue));
                            $iec104AddrValList[intval(trim($addrValueSplit[0]))] = trim($addrValueSplit[1]);

                        }
                        continue;
                    }
                    
                }
                $finalOutput = ["ModbusValues" =>$modbusAddrValList,"IEC104Values" => $iec104AddrValList];
            }
            
		
            
		
	
   

            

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
                
                if(strpos(strtolower($line),"serial1") !== false)
                {
                    $programState["ModbusSerial1"]=intval(trim($lnArr[1]));
                    continue;
                }

                if(strpos(strtolower($line),"serial2") !== false)
                {
                    $programState["ModbusSerial2"]=intval(trim($lnArr[1]));
                    continue;
                }

                if(strpos(strtolower($line),"serial3") !== false)
                {
                    $programState["ModbusSerial3"]=intval(trim($lnArr[1]));
                    continue;
                }

                if(strpos(strtolower($line),"serial4") !== false)
                {
                    $programState["ModbusSerial4"]=intval(trim($lnArr[1]));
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
