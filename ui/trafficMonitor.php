<?php
require_once 'controller/init.php';
include_once 'controller/trafficMonitorController.php';

$trafficMonitorController = new TrafficMonitorController();
//print_r($trafficMonitorController->getDataFromSharedMemory());
//exit;
/* Modbus Master Configuration Ajax calls */
if (isset($_POST) && !empty($_POST['ajaxTrafficMonitor'])) {

    //if ajax call to get modbus and iec104 mapping details
    if (strtolower($_POST['ajaxTrafficMonitor']) === "getalldetails") {

        $result = json_encode($trafficMonitorController->getAllMappingDetails()); //returns modbus and iec104 array
    }
    //ajax call to get data for specific row id
    else if (strtolower($_POST['ajaxTrafficMonitor']) === "updatedata") // you can write the variable name same as input name idas input in form element.
    {
	$result = json_encode($trafficMonitorController->getDataFromSharedMemory());
        echo $result;
        exit();
    } else if (strtolower($_POST['ajaxTrafficMonitor']) === "getdatatomonitor") // you can write the variable name same as input name idas input in form element.
    {

        $result = $trafficMonitorController->getDataFromTxt();
        echo $result;
        exit();
    }

    $_POST = array();

    echo $result;

    exit(); //returns the response to the ajax

}

?>
<!DOCTYPE html>

<!-- Header -->
<?php include "layout/header.php";?>

<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


    <!-- Main content -->
    <section class="content">

        <div class="row">
            <div class="col-md-12">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">  Traffic Monitor</h3>
                    </div>
                </div>
            </div>
        </div>

        <div class="row">
            <div class="col-md-6">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Modbus Master</h3>
                    </div>
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body table-responsive heightt">
                                    <table id="modbusMappingTable" class="table display" width="100%">
                                        <thead>
                                            <tr>
                                                <th>Row Id</th>
                                                <th>Address</th>
                                                <th>Value</th>
                                            </tr>
                                        </thead>
                                        <tbody id="mastervalue"></tbody>
                                        <thead>
                                            <tr>
                                                <th>Row Id</th>
                                                <th>Address</th>
                                                <th>Value</th>
                                            </tr>
                                        </thead>
                                    </table>

                                </div>
                            </div>
                        </div>
                    </div>
                </div>
            </div>
            <div class="col-md-6">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title ">IEC104 Mapping</h3>
                    </div>
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body table-responsive heightt">
                                    <table id="iec104MapppingTable" class="table table-bordered table-striped" width="100%">
                                        <thead>
                                            <tr>
                                                <th>Row Id</th>
                                                <th>Address</th>
                                                <th>Value</th>
                                            </tr>
                                        </thead>
                                        <tbody id="mastervalue"></tbody>
                                        <thead>
                                            <tr>
                                                <th>Row Id</th>
                                                <th>Address</th>
                                                <th>Value</th>
                                            </tr>
                                        </thead>
                                    </table>

                                </div>
                            </div>
                        </div>
                    </div>
                </div>
            </div>
        </div>

</div>

</section>
<!-- /.content -->
</div>
<!-- /.content-wrapper -->

<!-- Modals -->

<?php include 'layout/footer.php';?>

<?php
include 'scrollupp.php';
?>
<script src="assets/js/trafficMonitor.js"></script>



</html>