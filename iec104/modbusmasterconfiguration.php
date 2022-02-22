<?php
require_once 'controller/init.php';
require_once 'controller/modbusMasterConfigController.php';

$modbusMasterConfigController = new ModbusMasterConfigController();

// $configDetails = $modbusMasterConfigController->getConfigurationDetails();

/* Modbus Master Configuration Ajax calls */
if (isset($_POST) && !empty($_POST['ajaxCall'])) {

	//if ajax call to get configuration
	if ($_POST['ajaxCall'] === "getModbusMasterConfiguration") {

		$result = json_encode($modbusMasterConfigController->getConfigurationDetails()); //on successful updating retrieves previous data and updates it
	}
	//if ajax call to update rtu configuration
	else if (strtolower($_POST['ajaxCall']) === "editrtu") // you can write the variable name same as input name idas input in form element.
	{

		$status = $modbusMasterConfigController->updateRTUConfigurationDetails(); //updates configuration
		if ($status === "success") {
			$result = json_encode($modbusMasterConfigController->getConfigurationDetails()); //on successful updating retrieves previous data and updates it
		} else {
			$result = $status;
		}
	}

	//if ajax call to update modbus master tcp configuration
	else if (strtolower($_POST['ajaxCall']) === "edittcp") // you can write the variable name same as input name idas input in form element.
	{

		$status = $modbusMasterConfigController->updateTCPConfigurationDetails(); //updates configuration
		if ($status === "success") {
			$result = json_encode($modbusMasterConfigController->getConfigurationDetails()); //on successful updating retrieves previous data and updates it
		} else {
			$result = $status;
		}
	}

	$_POST = array();

	echo $result;

	exit(); //returns the response to the ajax

}

?>
<!DOCTYPE html>

<!-- Header -->
<?php include "layout/header.php"; ?>

<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


	<!-- Main content -->
	<section class="content">

		<div class="row">
			<div class="col-md-12">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">Modbus Master Configuration</h3>
					</div>
				</div>
			</div>
		</div>

		<!-- ======================= Modbus RTU Row ================================ -->
		<div class="row">
			<div class="col-md-3">
			</div>
			<div class="col-md-6">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">Modbus RTU Settings</h3>
					</div>
					<form id="modbusMasterRTUConfigForm" method="get">
						<div class="box-body with-border">
							<table class="table table-bordered table-striped">
								<!-- <tr>
									<td>1.</td>
									<td>Device ID :</td>
									<td><input type="text" class="slider form-control" id="description" value=""
											maxlength="30" required /></td>
								</tr> -->

								<tr>
									<th>Baud Rate :</th>
									<td>
										<select class="slider form-control" style="cursor: pointer;" name="baudrate" id="baudrate" required>
											<option value="">Select</option>
											<option value="1200">1200</option>
											<option value="4800">4800</option>
											<option value="9600">9600</option>
											<option value="19200">19200</option>
										</select>
									</td>
								</tr>
								<tr>
									<th>Data Bits :</th>
									<td>
										<input type="text" class="slider form-control" name="databits" id="databits" value="8" readonly />

										<!-- <select class="slider form-control" style="cursor: pointer;" id="databit">
											<option value="7">7</option>
											 <option value="8">8</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Stop Bits :</th>
									<td>
										<input type="text" class="slider form-control" name="stopbits" id="stopbits" value="1" readonly />
										<!-- <select class="slider form-control" style="cursor: pointer;" id="stopbit" readonly>
											<option value="1">1</option>
											<option value="2">2</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Parity :</th>
									<td>
										<input type="text" class="slider form-control" name="parity" id="parity" value="none" readonly />
									</td>
								</tr>

							</table>
						</div>
						<div>
							<center><button class="btn  btn-success btn-lg" style="width: 11%;" type='Submit' name='save' value='save'><i class="fa fa-save"></i>&nbsp;&nbsp; Save</button></center>

						</div>
						<br />
					</form>
				</div>
			</div>
		</div>
		<!-- ======================= Modbus RTU Row Ends ================================ -->

		<!-- ======================= Modbus TCP Row ================================ -->
		<div class="row">
			<div class="col-md-3">
			</div>
			<div class="col-md-6">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">Modbus TCP Settings</h3>
					</div>
					<form id="modbusMasterTCPConfigForm" method="get">
						<div class="box-body with-border">
							<table class="table table-bordered table-striped">
								<!-- <tr>
									<td>1.</td>
									<td>Device ID :</td>
									<td><input type="text" class="slider form-control" id="description" value=""
											maxlength="30" required /></td>
								</tr> -->

								<tr>
									<th>IP Address :</th>
									<td>
										<input type="text" id="ip" name="ip" required pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IP Address. E.g. 192.168.101.233" required />

										<!-- <select class="slider form-control" style="cursor: pointer;" id="databit">
											<option value="7">7</option>
											 <option value="8">8</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Port :</th>
									<td>
										<input type="number" min="1" max="65535" class="slider form-control" name="port" id="port" value="1" title="Port. E.g. 502 .Must be between 1-65535" required />
										<!-- <select class="slider form-control" style="cursor: pointer;" id="stopbit" readonly>
											<option value="1">1</option>
											<option value="2">2</option>
										</select> -->
									</td>
								</tr>


							</table>
						</div>
						<div>
							<center><button class="btn  btn-success btn-lg" style="width: 11%;" type='Submit' name='save' value='save'><i class="fa fa-save"></i>&nbsp;&nbsp; Save</button></center>

						</div>
						<br />
					</form>
				</div>
			</div>
		</div>
		<!-- ======================= Modbus TCP Row Ends ================================ -->
	</section>
	<!-- /.content -->
</div>
<!-- /.content-wrapper -->

<!-- Modals -->

<?php include 'layout/footer.php'; ?>

<?php
include 'scrollupp.php';
?>
<script src="assets/js/modbusmasterconfiguration.js"></script>



</html>