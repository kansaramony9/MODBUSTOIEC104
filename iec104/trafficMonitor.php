<?php
require_once 'controller/init.php';
include_once 'controller/trafficMonitorController.php';

$trafficMonitorController = new TrafficMonitorController();
$modelList = $trafficMonitorController->modelConfigModel->model_details->getAllModels();

/* Traffic Monitor Ajax calls */
if (isset($_POST) && !empty($_POST['ajaxTrafficMonitor'])) {

    //if ajax call to get slave Id for given model id
    if (strtolower($_POST['ajaxTrafficMonitor']) === "getslaveid") {

        $result = json_encode($trafficMonitorController->getSlaveIds());
        echo $result;
        exit();
    }
    if (strtolower($_POST['ajaxTrafficMonitor']) === "getallmodbusstr") {

        $result = json_encode($trafficMonitorController->getModbusStr()); //returns modbus and iec104 array
    }
    //ajax call to get data for specific row id
    else if (strtolower($_POST['ajaxTrafficMonitor']) === "getmodbusdata") // you can write the variable name same as input name idas input in form element.
    {

        $result = $trafficMonitorController->getDataFromTxt();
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
                        <h3 class="box-title"> Traffic Monitor</h3>
                    </div>
                </div>
            </div>
        </div>
        <div class="row">
            <div class="col-md-3">
            </div>
            <div class="col-md-6">
                <div class="box">
                    <form id="trafficMonitorForm" method="get">

                        <div class="box-body with-border">
                            <div class="col-md-5">

                                <table class="table table-bordered table-striped">

                                    <tr>
                                        <th>Model No :</th>
                                        <td>
                                            <select class="form-control select2" id="tmModelNo" name="model_details_id"
                                                onchange="onModelChange(this)" required>
                                                <option value="">Select</option>
                                                <?php
                                                // for ($iw = 0; $iw < sizeof($did); $iw++) {

                                                //     echo "<option value='$did[$iw]' > $dtype[$iw] </option>";

                                                // }
                                                foreach ($modelList as $list) {

                                                    echo "<option value='".$list['id']."'> ".$list['name']."</option>";

                                                }
                                                ?>
                                            </select>
                                        </td>
                                    </tr>
                                </table>
                            </div>
                            <div class="col-md-5">

                                <table class="table table-bordered table-striped">
                                    <tr>
                                        <th>Slave Id :</th>
                                        <td>
                                            <select class="form-control select2" id="tmSlaveId" name="sid" required>
                                                <option value="">Select</option>
                                            </select>
                                        </td>
                                    </tr>
                                </table>
                            </div>
                            <div >
                <center><button class="btn  btn-success btn-lg" style="width: 11%;" type='Submit' name='save'
                        value='save'><i class="fa fa-save"></i>&nbsp;&nbsp; Go</button>
                </center>

            </div>
                        </div>
                    </form>

                </div>

            </div>
            
            <br />
        </div>

        <div class="row">
            <div class="col-md-3"></div>
            <div class="col-md-6">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Modbus Master</h3>
                    </div>
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body table-responsive heightt">
                                    <table id="trafficMonitorTable" class="table display" width="100%">
                                        <thead>
                                            <tr>
                                                <th>Row Id</th>
                                                <th>Address</th>
                                                <th>Parameter Name</th>
                                                <th>Value</th>
                                            </tr>
                                        </thead>
                                        <tbody id="mastervalue"></tbody>
                                        <thead>
                                            <tr>
                                                <th>Row Id</th>
                                                <th>Address</th>
                                                <th>Parameter Name</th>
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