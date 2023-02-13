<?php
require_once 'controller/init.php';
include_once 'controller/trafficMonitorController.php';
include_once 'controller/iecConfigController.php';

$trafficMonitorController = new TrafficMonitorController();
$allDeviceList = $trafficMonitorController->getAllDeviceList();
$iecConfigController = new IECConfigController();
$configDetails = $iecConfigController->getConfigurationDetails();

//print_r($trafficMonitorController->getDataFromSharedMemory());
//exit;
/* Modbus Master Configuration Ajax calls */
if (isset($_POST) && !empty($_POST['ajaxTrafficMonitor'])) {

    //if ajax call to get modbus and iec104 mapping details
    if (strtolower($_POST['ajaxTrafficMonitor']) === "getalldetails") {

        $result = json_encode($trafficMonitorController->getAllMappingDetails()); //returns modbus and iec104 array
    }

    //if ajax call to get modbus and iec104 mapping details
    if ($_POST['ajaxTrafficMonitor'] === "getDeviceAddressDetails") {
        $searchDevice = $_POST["searchDevice"];

        $result = json_encode($trafficMonitorController->getMappingDetailsForGivenDevice( $searchDevice)); //returns modbus and iec104 array
    }

    //if ajax call to get modbus/digital input and iec104 data
    if ($_POST['ajaxTrafficMonitor'] === "getDeviceData") {
        $searchDevice = $_POST["searchDevice"];

        $result = json_encode($trafficMonitorController->getDeviceData( $searchDevice)); //returns modbus and iec104 array
    }

    //ajax call to get iec104 all client connection state and program running state
    if ($_POST['ajaxTrafficMonitor'] === "getConnectionAndProgramState") {

        $result = json_encode($trafficMonitorController->getConnectionAndProgramState()); //returns modbus and iec104 array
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
			
        <!-- ################################ Search Filter Col Starts ################### -->
			<div class="col-md-5">
				<div class="box">
					<!-- <div class="box-header with-border">
						<h3 class="box-title">Modbus RTU Settings</h3>
					</div> -->
					<form id="deviceSearchForm" method="get">
						<div class="box-body with-border">
							<table class="table table-bordered table-striped">
								<!-- <tr>
									<td>1.</td>
									<td>Device ID :</td>
									<td><input type="text" class="slider form-control" id="description" value=""
											maxlength="30" required /></td>
								</tr> -->

								<tr>
									<th>Select Device :</th>
									<td>
										<select class="slider form-control" style="cursor: pointer;width:auto" name="deviceSearch" id="deviceSearchSelect" required>
											<option value="">Select</option>
                                            <?php
                                                foreach ($allDeviceList as $key => $value) {
                                                    echo "<option value='$key' > $value </option>";
                                                }
                                            ?>
										</select>
									</td>
                                    <td>
                                        <div>
                                            <button class="btn  btn-success btn-lg" style="width: auto;" type='Submit' name='save' value='save'><i class="fa fa-filter"></i>&nbsp;&nbsp; Search</button>

                                        </div>
                                    </td>
								</tr>
								

							</table>
                            
						</div>
						
						<br />
					</form>
				</div>
			</div>
<!-- ################################ /. Search Filter Col Ends ################### -->

        <!-- ################################ IEC104 Client Connection Col Starts ################### -->

            <div class="col-md-3">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">IEC104 Client Connection State</h3>
					</div>
					<div class="box-body">
						
                        <div class="box-body table-responsive">
                            <table class="table table-bordered table-striped" id="example1" width="auto">
                                <tr>
                                    <th><?php  echo $configDetails['ip1']; ?></th>
                                    <td id="ip1State"></td>
                                </tr>
                                <tr>
                                    <th><?php  echo $configDetails['ip2']; ?></th>
                                    <td id="ip2State"></td>
                                </tr>
                                <tr>
                                    <th><?php  echo $configDetails['ip3']; ?></th>
                                    <td id="ip3State"></td>
                                </tr>
                                <tr>
                                    <th><?php  echo $configDetails['ip4']; ?></th>
                                    <td id="ip4State"></td>
                                </tr>
                                <tr>
                                    <th><?php  echo $configDetails['ip5']; ?></th>
                                    <td id="ip5State"></td>
                                </tr>
                                <tr>
                                    <th><?php  echo $configDetails['ip6']; ?></th>
                                    <td id="ip6State"></td>
                                </tr>
                                <tr>
                                    <th><?php  echo $configDetails['ip7']; ?></th>
                                    <td id="ip7State"></td>
                                </tr>
                                <tr>
                                    <th><?php  echo $configDetails['ip8']; ?></th>
                                    <td id="ip8State"></td>
                                </tr>
                            </table>
                        </div>
							
							
                    </div>
                </div>
			</div>
<!-- ################################ /.IEC104 Client Connection Col Ends ################### -->

        <!-- ################################ Program state Col Starts ################### -->

            <div class="col-md-3">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">All Programs Status</h3>
					</div>
					<div class="box-body">
						
                        <div class="box-body table-responsive">
                            <table class="table table-bordered table-striped" id="example1" width="auto">
                                <tr>
                                    <th>Modbus Master TCP</th>
                                    <td id="modbusTCPProgState"></td>
                                </tr>
                                <tr>
                                    <th>Modbus Master Serial</th>
                                    <td id="modbusSerialProgState"></td>
                                </tr>
                                <tr>
                                    <th>Digital Read</th>
                                    <td id="digitalProgState"></td>
                                </tr>
                                <tr>
                                    <th>IEC104 Slave</th>
                                    <td id="iec104SlaveState"></td>
                                </tr>
                            </table>
                        </div>
							
							
                    </div>
                </div>
			</div>
		</div>
<!-- ################################ /.Program state Col Ends ################### -->

        <div class="row">
            <div class="col-md-6" id="diTableDiv">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Digital Input</h3>
                    </div>
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body table-responsive heightt">
                                    <table id="diTable" class="table display" width="100%">
                                        <!-- <thead>
                                            <tr>
                                                <th>Row Id</th>
                                                <th>Address</th>
                                                <th>Value</th>
                                            </tr>
                                        </thead> -->
                                        <!-- <tbody id="mastervalue"></tbody> -->
                                        <!-- <thead>
                                            <tr>
                                                <th>Row Id</th>
                                                <th>Address</th>
                                                <th>Value</th>
                                            </tr>
                                        </thead> -->
                                    </table>

                                </div>
                            </div>
                        </div>
                    </div>
                </div>
            </div>

            <div class="col-md-6" id="modbusMasterTableDiv">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Modbus Master</h3>
                    </div>
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body table-responsive heightt">
                                    <table id="modbusMappingTable" class="table display" width="100%">
                                        <!-- <thead>
                                            <tr>
                                                <th>Row Id</th>
                                                <th>Address</th>
                                                <th>Value</th>
                                            </tr>
                                        </thead> -->
                                        <!-- <tbody id="mastervalue"></tbody> -->
                                        <!-- <thead>
                                            <tr>
                                                <th>Row Id</th>
                                                <th>Address</th>
                                                <th>Value</th>
                                            </tr>
                                        </thead> -->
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
                                        <!-- <thead>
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
                                        </thead> -->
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