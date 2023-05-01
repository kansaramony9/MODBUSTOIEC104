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

        /* Update Serial Port 1 */
        $deviceDetails = array('baudrate' => $_POST['baudrate1'], 'databits' =>$_POST['databits1'], 'stopbits' => $_POST['stopbits1'], 'parity' =>$_POST['parity1'], 'serial_port' => $_POST['serial_port1'],"connection_type" => $_POST['connection_type1']);
        $status1 = $this->modbusMasterRTUConfigModel->updateConfig($deviceDetails);

        /* Update Serial Port 2 */
        $deviceDetails = array('baudrate' => $_POST['baudrate2'], 'databits' =>$_POST['databits2'], 'stopbits' => $_POST['stopbits2'], 'parity' =>$_POST['parity2'], 'serial_port' => $_POST['serial_port2'],"connection_type" => $_POST['connection_type2']);

        $status2 = $this->modbusMasterRTUConfigModel->updateConfig($deviceDetails);

        return $status2;
    }
}
