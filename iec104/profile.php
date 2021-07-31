<?php
require_once 'controller/init.php';
require_once 'controller/modelConfigController.php';


$modelConfigController = new modelConfigController();

$modelSlaveListView = $modelConfigController->renderModelSlaveList();

/*  Model slave config Ajax calls*/

if (isset($_POST) && !empty($_POST['getModelSlave'])) {

    $id = $_POST['getModelSlave']; // you can write the variable name same as input in form element.

    //Perform any operations on this variable and send in response whatever you want it will send the response to success function of jquery ajax and you can check response in `data`
    // echo json_encode( $cars[$days);
    
    $jsonData = $modelConfigController->modelConfigModel->model_details->getModelSlaveById($id) ;

    
    echo json_encode($jsonData);
    $_POST = array();
    exit(); //to avoid sending garbage
}

if (isset($_POST) && !empty($_POST['ajaxSlaveConfigCall'])) {

    if (strtolower($_POST['ajaxSlaveConfigCall']) === "edit") // you can write the variable name same as input in form element.
    {
        $status = $modelConfigController->updateModelSlaveId();
        // $jsonData = json_encode($modelConfigController->mdbus_DeviceList[(int) $rowid]);
        // $_POST = array();

        // if ($status === "success") {
        //     $mdbusView = $modelConfigController->renderModbusDeviceList();
        //     echo $mdbusView;

        // } else {
        //     echo $status;

        // }
        // echo "gg";

        // exit(); //returns the response to the ajax
    } else if (strtolower($_POST['ajaxSlaveConfigCall']) === "add") // you can write the variable name same as input in form element.
    {
        $status = $modelConfigController->addSlaveModbusStr();
        // $jsonData = json_encode($modelConfigController->mdbus_DeviceList[(int) $rowid]);
        // $_POST = array();

        // if ($status === "success") {
        //     $mdbusView = $modelConfigController->renderModbusDeviceList();
        //     echo $mdbusView;

        // } else {
            
        //     echo $status;
        // }
        // echo $status;

        // exit(); //returns the response to the ajax
    } 
    else if (strtolower($_POST['ajaxSlaveConfigCall']) === "delete") // you can write the variable name same as input in form element.
    {

        $sid = $_POST["sid"];
        $status = $modelConfigController->pModel->modbus_str->deleteBySlaveId($sid);

        $_POST = array();
        

      
        // echo "gg";

    }
    $_POST = array();

    if ($status === "success") {
        $modelSlaveListView = $modelConfigController->renderModelSlaveList();

        echo json_encode(array("ModelSlave_Table" => $modelSlaveListView));
        

    } else {
        echo $status;

    }

    exit(); //returns the response to the ajax

}
/* Modbus Ajax Call ends */


?>
<!-- Header -->
<?php include "layout/header.php";?>



<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


    <!-- Main content -->
    <section class="content">


        <div class="row">
            <div class="col-md-3">
            </div>
            <div class="col-md-6">
                <div class="box">
                    <form id="addModelSlaveConfigForm" method="get">
                        <div class="box-body with-border">
                            <table class="table table-bordered table-striped">


                                <tr>
                                    <th>Model No :</th>
                                    <td>
                                        <select class="form-control select2" id="msModelNo" name="model_details_id"
                                            required>
                                            <option value="">Select</option>
                                            <?php
                                                // for ($iw = 0; $iw < sizeof($did); $iw++) {

                                                //     echo "<option value='$did[$iw]' > $dtype[$iw] </option>";

                                                // }
                                                foreach ($modelConfigController->modelList as $list) {

                                                    echo "<option value='".$list['id']."'> ".$list['name']."</option>";

                                                }
                                                ?>
                                        </select>
                                    </td>
                                </tr>
                                <tr>
                                    <th>Slave Id :</th>
                                    <td>
                                        <input type="number" class="slider form-control" name="sid" id="msSlaveId"
                                            min="1" max="255" value="1" />


                                    </td>
                                </tr>

                            </table>
                        </div>
                        <div>
                            <center><button class="btn  btn-success btn-lg" style="width: 11%;" type='Submit'
                                    name='save' value='save'><i class="fa fa-save"></i>&nbsp;&nbsp; Save</button>
                            </center>

                        </div>
                        <br />
                    </form>
                </div>
            </div>
        </div>

        <!-- Model Modbus Str  -->
        <div class="row">
            <div class="col-md-12">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Model Modbus String</h3>
                        <div class="box-tools pull-right">
                           
                            
                        </div>
                    </div>  
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body table-responsive">
                                    
                                    
                                    <div id="modelSlaveTableHTMLLocation"><?php echo $modelSlaveListView; ?></div>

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
<?php include 'modals.php';?>

<?php include 'layout/footer.php';?>

<?php
include 'scrollupp.php';
?>
<script src="assets/js/profile.js"></script>