<?php
include_once "model/modbusMasterConfigModel.php";
include_once "model/Modbus_str.php";
include_once "model/profileModel.php";

class ModbusMasterConfigController
{
    public $modbusMasterConfigModel;

    public function __construct()
    {
        $this->modbusMasterConfigModel = new ModbusMasterConfigModel();
    }

    public function getConfigurationDetails()
    {
        $details = $this->modbusMasterConfigModel->getConfigurations();
        if ($details === "fail") {
            return null;
        }
        return $details;
    }

    public function updateConfigurationDetails()
    {

        $baudrate = $_POST['baudrate'];
        $databits = $_POST['databits'];
        $stopbits = $_POST['stopbits'];
        $parity = $_POST['parity'];
        $port = $_POST['port'];
        $enable = $_POST['enableSwitch'];

        if ($enable == "true") {
            $enable = 1;
        } else {
            $enable = 0;
        }

        $deviceDetails = array('port' => $port, "enable" => $enable, 'baudrate' => $baudrate, 'databits' => $databits, 'stopbits' => $stopbits, 'parity' => $parity);

        $status = $this->modbusMasterConfigModel->updateConfig($deviceDetails);

        return $status;
    }

    public function enablePort()
    {
        $profileModel = new profileModel();
        $port = $_POST['port'];
        $enable = $_POST['enableSwitch'];

        if ($enable == "true") {
            $enable = 1;
        } else {
            $enable = 0;
        }

        $deviceDetails = array('port' => $port, "enable" => $enable);

        $status = $this->modbusMasterConfigModel->setPortEnableProp($deviceDetails);

        $modbusDeviceList = $profileModel->modbus_str->getAllModbusDevice();

        if (count($modbusDeviceList) != 0) {
            foreach ($modbusDeviceList as $rowid => $value) {
                if ($value["port"] == $port) {
                    $profileModel->deleteModbusDevice($rowid);
                }
            }
        }
        return $status;
    }
}
