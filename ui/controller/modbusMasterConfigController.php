<?php
include_once "model/modbusMasterRTUConfigModel.php";


class ModbusMasterConfigController
{
    public $modbusMasterRTUConfigModel;
    public $modbusMasterTCPConfigModel;

    public function __construct()
    {
        $this->modbusMasterRTUConfigModel = new ModbusMasterRTUConfigModel();
    }

    public function getConfigurationDetails()
    {
        $details = $this->modbusMasterRTUConfigModel->getConfigurations();
        if ($details === "fail") {
            return null;
        }

        return $details;
    }

    public function updateRTUConfigurationDetails()
    {

        $baudrate = $_POST['baudrate'];
        $databits = $_POST['databits'];
        $stopbits = $_POST['stopbits'];
        $parity = $_POST['parity'];
        $serial_port = $_POST['serial_port'];
        $connection_type = $_POST['connection_type'];

        $deviceDetails = array('baudrate' => $baudrate, 'databits' => $databits, 'stopbits' => $stopbits, 'parity' => $parity, 'serial_port' => $serial_port, 'connection_type' => $connection_type);

        $status = $this->modbusMasterRTUConfigModel->updateConfig($deviceDetails);

        return $status;
    }
}
