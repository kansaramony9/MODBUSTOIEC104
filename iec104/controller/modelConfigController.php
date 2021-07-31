<?php
include_once "model/modelConfigModel.php";
include_once "model/profileModel.php";
include_once "functions.php";

class modelConfigController
{
    public $pModel;
    public $modelConfigModel;
    public $mdbus_DeviceList;
    public $mdbus_functionTypeList;
    public $mdbus_dataFormatList;
    public $mdbus_unmappedDeviceList;

    public $modelList;
    public $modelModbusList;
    public $parameterList;

    public function __construct()
    {
        $this->pModel = new profileModel();
        $this->modelConfigModel = new modelConfigModel();
        $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();

        $this->mdbus_functionTypeList = $this->pModel->getAllModbusFunctionTypes();
        $this->mdbus_dataFormatList = $this->pModel->getAllModbusDataFormat();
        $this->modelList = $this->modelConfigModel->model_details->getAllModels();
        $this->modelModbusList = $this->modelConfigModel->model_modbus->getAllList();

        $this->parameterList = $this->modelConfigModel->parameter_name->getAllParameters();


    }

    public function getAllModelList()
    {
        $this->modelList = $this->modelConfigModel->model->getModbusUnmappedDeviceList();
        return $this->modelList;

    }
    public function render()
    {
        if (isset($_POST['delete'])) {
            $srno = $_POST['sr'];

            $this->pModel->deleteModbusDevice($srno);
            // header('Location:profile.php');

        }

        if (isset($_POST['delete1'])) {
            $mapid = $_POST['sr1'];
            $rowid = $_POST['sr2'];
            $this->pModel->deleteIEC104SlaveDevice($rowid, $mapid);
            // header('Location:profile.php');

        }

    }
    public function renderModelList()
    {
     
        $list = $this->modelList;

        include 'view/modelView.php';
        return $tblView;
    }

    public function addModel()
    {

        //get data from form
        $name = $_POST['name'];

      
        $details = array("name" => $name);

        //add to db
        $status = $this->modelConfigModel->model_details->insert($details);
        if ($status === "success") {
            $this->modelList = $this->modelConfigModel->model_details->getAllModels();
        }
        return $status;
    }

    public function updateModel()
    {

        $id = $_POST['id'];
        $name = $_POST['name'];
      

      
        $deviceDetails = array("id" => $id, "name" => $name);

        $status = $this->modelConfigModel->model_details->updateModel($deviceDetails);
        if ($status === "success") {
            $this->modelList = $this->modelConfigModel->model_details->getAllModels();
        }
        return $status;
    }


    public function deleteModel()
    {
        $id = $_POST['rowid'];

        $deleteModel = $this->modelList[(int)$id];
        
        $status = $this->pModel->modbus_str->deleteByModelId($id); //delete modbus str for give model id
        $status = $this->modelConfigModel->model_modbus->deleteByModelId($id); //delete model modbus model id
        $status = $this->modelConfigModel->model_details->delete($id); //delete model modbus model id
      
        if ($status === "success") {
            $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();
            $this->modelModbusList = $this->modelConfigModel->model_modbus->getAllList();
            $this->modelList = $this->modelConfigModel->model_details->getAllModels();
        }
        return $status;

    }

    public function renderModelModbusList()
    {
     
        $list = $this->modelModbusList;
        $functionTypeList = $this->mdbus_functionTypeList;
        $dataFormatList = $this->mdbus_dataFormatList;
        include 'view/modelModbusView.php';
        return $tblView;
    }


   
  
 
    public function addModelModbusConfig()
    {

        $model_details_id = $_POST['model_details_id'];
        $ftype = $_POST['function_code'];
        $dtype = $_POST['data_format'];
        $point = $_POST['points'];
        $startadd = $_POST['startadd'] ;
        $parameter_type = $_POST['parameter_type'];
        
    

        $hh = decToHex($startadd);

        $totalReg = $point;
        if ($dtype > 3) {
            $totalReg = $point * 2;
        }

       

        $deviceDetails = array("model_details_id" => $model_details_id, "function_code" => $ftype, "data_format" => $dtype, "sadd" => $startadd, "points" => $point, "parameter_type" => $parameter_type);

        $status = $this->modelConfigModel->model_modbus->insertDevice($deviceDetails);
        if ($status === "success") {
            $this->modelModbusList = $this->modelConfigModel->model_modbus->getAllList();
        }
        return $status;
    }

    public function updateModelModbusConfig()
    {

        $id = $_POST['id'];
        $model_details_id = $_POST['model_details_id'];
        $ftype = $_POST['function_code'];
        $dtype = $_POST['data_format'];
        $point = $_POST['points'];
        $startadd = $_POST['startadd'] ;
        $parameter_type = $_POST['parameter_type'];
         
        $deviceDetails = array("id" => $id,"model_details_id" => $model_details_id, "function_code" => $ftype, "data_format" => $dtype, "sadd" => $startadd, "points" => $point,"parameter_type" => $parameter_type);

        $status = $this->modelConfigModel->model_modbus->update($deviceDetails);


        if ($status === "success") {
            $this->updateModbusStr($deviceDetails);
            $this->modelModbusList = $this->modelConfigModel->model_modbus->getAllList();
        }
        return $status;
    }

    public function deleteModelModbusConfig()
    {
        $id = $_POST['rowid'];

        $deleteModelModbus = $this->modelModbusList[(int)$id];
        
        $status = $this->pModel->modbus_str->deleteByModelModbusId($id); //delete modbus str for give model modbus id
        $status = $this->modelConfigModel->model_modbus->delete($id); //delete model modbus 
      
        if ($status === "success") {
            
            $this->modelModbusList = $this->modelConfigModel->model_modbus->getAllList();
            $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();
        }
        return $status;

    }
    public function renderModbusStr()
    {
        $deviceList = $this->mdbus_DeviceList;
        $functionTypeList = $this->mdbus_functionTypeList;
        $dataFormatList = $this->mdbus_dataFormatList;

        include 'view/modbusStrListView.php';
        return $tblView;
    }

    public function addSlaveModbusStr()
    {

        $modelDetailsId =  $_POST['model_details_id'];
        $slaveId = $_POST['sid'];
        $modelModbusList = $this->modelConfigModel->model_modbus->getModbusByModelId($modelDetailsId);

        if(!$modelModbusList){
            return "No modbus string found for current model";
        }

        // if(count($this->pModel->modbus_str->getListByModelId($modelDetailsId))){
        //     return $this->pModel->modbus_str->updateSlaveId($modelDetailsId,$slaveId);
        // }
        if(count($this->pModel->modbus_str->getListBySlaveId($slaveId))){
            return "Failed! Slave Id '".$slaveId."' already exist";
        }

        

        foreach($modelModbusList as $modelMdbs){
        
            //fetching predefined modbus string for current model
            $desc = "Modbus string for model ".$modelDetailsId;
            $ftype = $modelMdbs['function_code'];
            $dtype = $modelMdbs['data_format'];
            $point = $modelMdbs['points'];
            $startadd = $modelMdbs['sadd'] - 1;
            $startadd_row = $modelMdbs['sadd'];

            $hh = decToHex($startadd);

            $totalReg = $point;
            if ($dtype > 3) {
                $totalReg = $point * 2;
            }

            $phex = dechex($totalReg);
            if ((strlen($phex) == 2) || (strlen($phex) == 1)) {
                $x21 = '00';

            } else {
                $x21 = '0';
            }

            if (strlen($phex) == 1) {
                $x55 = '0' . $phex;
            } else {
                $x55 = $phex;
            }

            if ( $slaveId <= 9) {
                $xsadd = '0' .  $slaveId;
            } else {
                $xsadd =  $slaveId;
            }
            $xftype = '0' . $ftype;

            // define('CRC16POLYN', 0xA001);
            $x = $xsadd;
            $x1 = $xftype;
            $x2 = $hh[0];
            $x3 = $hh[1];
            $x4 = $x21;
            $x5 = $x55;
            $rawquery = "$x$x1$x2$x3$x4$x5";
            $crcHex = decToHex(CRC16Normal(hex2bin($rawquery)));
            // $crcHex = str_split($crc, 2);
            $switch = $crcHex[1] . $crcHex[0];
            $crcDec = hexdec($switch);
            $hexArray = decToHex($startadd);

            $deviceDetails = array("sid" =>  $slaveId,"model_details_id" =>  $modelDetailsId,"model_modbus_id" =>  $modelMdbs["id"], "fun" => $ftype, "data_format" => $dtype, "sadd" => $startadd_row, "sadd_H" => $hexArray[0], "sadd_L" => $hexArray[1],
                "points" => $point, "len" => $totalReg, "description" => $desc, "crc" => $crcDec, "crc_H" => $crcHex[1], "crc_L" => $crcHex[0]);

            $status = $this->pModel->modbus_str->insertDevice($deviceDetails);
            if ($status === "success") {
                
                $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();
            }
        }
        return $status;
    }


    public function updateModbusStr($modelMdbs)
    {

        $desc = "Modbus string for model ".$modelMdbs["model_details_id"];

        $ftype = $modelMdbs['function_code'];
        $dtype = $modelMdbs['data_format'];
        $point = $modelMdbs['points'];
        $startadd = $modelMdbs['sadd'] - 1;
        $startadd_row = $modelMdbs['sadd'];
        $modelDetailsId = $modelMdbs["model_details_id"];
        $modelMod = $modelMdbs["model_details_id"];
        $modelModbusId = $modelMdbs["id"];
        
        $modbusStrList = $this->pModel->modbus_str->listByModelIdModbusid($modelDetailsId,$modelModbusId);

        if(!count($modbusStrList)){
            return "No modbus string found";
        }

        foreach ($modbusStrList as $key => $value) {
         
        
            $slaveId = $value["sid"];
            
            $hh = decToHex($startadd);

            $totalReg = $point;
            if ($dtype > 3) {
                $totalReg = $point * 2;
            }

            $phex = dechex($totalReg);
            if ((strlen($phex) == 2) || (strlen($phex) == 1)) {
                $x21 = '00';

            } else {
                $x21 = '0';
            }

            if (strlen($phex) == 1) {
                $x55 = '0' . $phex;
            } else {
                $x55 = $phex;
            }

            if ( $slaveId <= 9) {
                $xsadd = '0' .  $slaveId;
            } else {
                $xsadd =  $slaveId;
            }
            $xftype = '0' . $ftype;

            // define('CRC16POLYN', 0xA001);
            $x = $xsadd;
            $x1 = $xftype;
            $x2 = $hh[0];
            $x3 = $hh[1];
            $x4 = $x21;
            $x5 = $x55;
            $rawquery = "$x$x1$x2$x3$x4$x5";
            $crcHex = decToHex(CRC16Normal(hex2bin($rawquery)));
            // $crcHex = str_split($crc, 2);
            $switch = $crcHex[1] . $crcHex[0];
            $crcDec = hexdec($switch);
            $hexArray = decToHex($startadd);

            $deviceDetails = array("rowid" => $value["rowid"],  "sid" =>  $slaveId,"model_details_id" =>  $modelDetailsId,"model_modbus_id" =>  $modelModbusId, "fun" => $ftype, "data_format" => $dtype, "sadd" => $startadd_row, "sadd_H" => $hexArray[0], "sadd_L" => $hexArray[1],
                "points" => $point, "len" => $totalReg, "description" => $desc, "crc" => $crcDec, "crc_H" => $crcHex[1], "crc_L" => $crcHex[0]);

            $status = $this->pModel->modbus_str->updateDevice($deviceDetails);
            if ($status === "success") {
                $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();
            }
        }
    }
    public function deleteModbusDevice()
    {
        $rowid = $_POST['rowid'];

        $status = $this->pModel->deleteModbusDevice($rowid);
        if ($status === "success") {
            $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();
            $this->iec104_mappedList = $this->pModel->map->getAllMappedList();

        }
        return $status;

    }

    public function renderModelSlaveList()
    {
        $list = $this->modelConfigModel->model_details->getAllModelSlaveList();

        include 'view/profileModelSlaveView.php';
        return $tblView;
    }




    public function updateModelSlaveId()
    {

        $modelDetailsId = $_POST['model_details_id'];
        $slaveId = $_POST['sid'];
        $name = $_POST['name'];

        if(count($this->pModel->modbus_str->getListBySlaveId($slaveId))){
            return "Failed! Slave Id '".$slaveId."' already exist";
        }


        $status =  $this->pModel->modbus_str->updateSlaveId($modelDetailsId,$slaveId);
       
        return $status;
    }
    public function updateAIDI()
    {

        $rowid = $_POST['erowid'];
        $channel = $_POST['echannel'];
        $type = $_POST['etype'];
        $description = $_POST['edescription'];

        $aidiDetails = array("rowid" => $rowid, "type" => $type, "description" => $description, "channel" => $channel);

        $status = $this->pModel->card->updateAIDIDetails($aidiDetails);
        if ($status === "success") {
            $this->aidi_List = $this->pModel->card->getAllAIDIList();
        }
        return $status;
    }

    
    public function deleteMapping()
    {
        $mapid = $_POST['mapid'];
        $device = $_POST['device'];

        $status = $this->pModel->deleteIEC104SlaveDevice($device, $mapid);

        if ($status === "success") {
            $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();
            $this->iec104_mappedList = $this->pModel->map->getAllMappedList();
            
            $this->aidi_unmappedList = $this->pModel->card->getAIDIUnmappedList();
        }
        return $status;
    }


}
