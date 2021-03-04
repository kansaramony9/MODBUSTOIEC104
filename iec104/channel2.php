<?php
require_once 'controller/init.php';
require_once 'controller/iecConfigController.php';

$iecConfigController = new IECConfigController();

$configDetails = $iecConfigController->getConfigurationDetails();

/* IEC Configuration Ajax calls */
if (isset($_POST) && !empty($_POST['ajaxCall'])) {
// //if ajax call to get configuration
    //     if ($_POST['ajaxCall'] === "getIECConfig") // you can write the variable name same as input name idas input in  form element.
    //     {

//         $result = json_encode($iecConfigController->getConfigurationDetails()); //updates configuration

//     }
    //if ajax call to update configuration
    if (strtolower($_POST['ajaxCall']) === "edit") // you can write the variable name same as input name idas input in  form element.
    {

        $status = $iecConfigController->updateConfigurationDetails(); //updates configuration
        if ($status === "success") {
            $result = json_encode($iecConfigController->getConfigurationDetails()); //on successful updating retrieves previous data and updates it
        } else {
            $result = $status;
        }
    }

    $_POST = array();

    echo $result;

    exit(); //returns the response to the ajax

}
?>
<!-- Header -->
<?php include "layout/header.php";?>

<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


	<!-- Main content -->
	<section class="content">


		<!-- Main content -->
		<section class="content">
			<form id="updateChannelForm" method="post">
				<div class="row">
					<div class="col-md-12">
						<div class="box">
							<div class="box-header with-border">
								<h3 class="box-title">IEC 104 Configration </h3>

								<div class="box-tools pull-right">
									<!--<button style="padding:3px 12px;"; type="button" title="Add Slave Address" class="btn btn-success pull-right" data-toggle="modal" data-target="#modal-default-11"  >
					<i class="fa fa-plus">Add Channel</i>
				</button>-->
								</div>
							</div>
						</div>
					</div>

					<div class="col-md-12">
						<div class="box">
							<div class="box-header with-border">
								<table class="table table-bordered">
									<td>Port No.</td>
									<td><input type="text" name="port" id="port"
											value="<?php echo $configDetails['port']; ?>" required></td>
								</table>
							</div>
						</div>
					</div>
					<div class="col-md-6">
						<div class="box">
							<div class="box-body with-border">
								<table class="table table-bordered">
									<tr>
										<td>Server IP Address 1 :<p class="text-red">
												(Primary)
											</p>
										</td>
										<td><input type="text" name="ip1" id="ip1"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo $configDetails['ip1']; ?>" required>

										</td>
									</tr>

									<tr>
										<td>Server IP Address 2 :</td>
										<td><input type="text" name="ip2" id="ip2"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo $configDetails['ip2']; ?>" required></td>
									</tr>
								</table>
							</div>
						</div>
					</div>
					<div class="col-md-6">
						<div class="box">
							<div class="box-body with-border">
								<table class="table table-bordered">
									<tr>
										<td>Server IP Address 3 :</td>
										<td><input type="text" name="ip3" id="ip3"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo $configDetails['ip3']; ?>" required></td>
									</tr>

									<tr>
										<td>Server IP Address 4 :</td>
										<td><input type="text" name="ip4" id="ip4"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo $configDetails['ip4']; ?>" required></td>
									</tr>
								</table>
							</div>
						</div>
					</div>
					<div class="col-md-10" id="reloadPageRow">
								<p class="text-red pull-right">

								</p>
							</div>
							<div class="col-md-2" id="reloadPageRow">

								<p class="text-red">
									*Maimum 4 clients are allowed.
							</div>
				</div>
				<div class="row" >
					<div class="col-md-12">
						<div class="box">
							<div class="box-body with-border">

								<div class="col-md-6">
									<table class="table table-bordered">
										<tr>
											<td>Intermediate State Suppression Time (ms):</td>
											<td><input type="text" name="stime" id="stime"
													value="<?php echo $configDetails['stime']; ?>"
													class="slider form-control" readonly></td>
										</tr>
										<tr>
											<td>Select /Execute Time Out(sec):</td>
											<td><input type="text" name="outtime" id="outtime"
													value="<?php echo $configDetails['outtime']; ?>"
													class="slider form-control" readonly></td>
										</tr>
										<tr>
											<td>Default Command Type:</td>
											<td><select class="form-control select2" name="ctype" id="ctype" readonly >
													<option value="0">Persisted</option>
													<option value="1">Short Duration Pulse</option>
													<option value="2">Long Duration Pulse</option>
												</select></td>
										</tr>
									</table>
								</div>
							</div>
						</div>
					</div>
				</div>
				<div class="row">
					<div class="col-md-12">
						<div class="box">
							<div class="box-body with-border">
								<div class="col-md-6">
									<table class="table table-bordered">
										<tr>
											<td>T0:</td>
											<td><input type="text" name="t0" id="t0"
													value="<?php echo $configDetails['t0']; ?>"
													class="slider form-control" required></td>
										</tr>
										<tr>
											<td>T2:</td>
											<td><input type="text" name="t2" id="t2"
													value="<?php echo $configDetails['t2']; ?>"
													class="slider form-control" required></td>
										</tr>
										<tr>
											<td>K:</td>
											<td><input type="text" name="k" id="k"
													value="<?php echo $configDetails['k']; ?>"
													class="slider form-control" required>
											</td>
										</tr>
									</table>
								</div>
								<div class="col-md-6">
									<table class="table table-bordered">
										<tr>
											<td>T1:</td>
											<td><input type="text" name="t1" id="t1"
													value="<?php echo $configDetails['t1']; ?>"
													class="slider form-control" required></td>
										</tr>
										<tr>
											<td>T3:</td>
											<td><input type="text" name="t3" id="t3"
													value="<?php echo $configDetails['t3']; ?>"
													class="slider form-control" required></td>
										</tr>
										<tr>
											<td>W:</td>
											<td><input type="text" name="w" id="w"
													value="<?php echo $configDetails['w']; ?>"
													class="slider form-control" required>
											</td>
										</tr>
									</table>
								</div>
							</div>
						</div>
					</div>
				</div>
				<div class="row">
					<div class="col-md-12">
						<div class="box">
							<div class="box-body with-border">
								<div class="col-md-6">
									<table class="table table-bordered">
										<tr>
											<td>ASDU Address:</td>
											<td><input type="text" name="asdu" id="asdu"
													value="<?php echo $configDetails['asdu']; ?>"
													class="slider form-control" required></td>
										</tr>
										<tr>
											<td>Periodic 1(sec.):</td>
											<td><input type="text" name="p1" id="p1"
													value="<?php echo $configDetails['p1']; ?>"
													class="slider form-control" required></td>
										</tr>

									</table>
								</div>
								<div class="col-md-6">
									<table class="table table-bordered">

										<tr>
											<td>Periodic Enable:</td>
											<td><select class="form-control select2" id="penable" name="penable">
													<option value="0">True</option>
													<option value="1">False</option>
												</select> </td>
										</tr>
										<tr>
											<td>Connection Timeout(ms):</td>
											<td><input type="text" name="ctime" id="ctime"
													value="<?php echo $configDetails['ctime']; ?>"
													class="slider form-control" readonly></td>
										</tr>
									</table>
								</div>
							</div>
						</div>
					</div>
				</div>
				<center><button class="btn btn-success " type='Submit' name='save' value='save'>Save</button> </center>
			</form>
		</section>
		<!-- /.content -->
</div>
<!-- /.content-wrapper -->

<!-- Modals -->

<?php include 'layout/footer.php';?>

<?php
include 'scrollupp.php';
?>
<script src="assets/js/iecConfig.js"></script>
<script>
	$('#ctype').val("<?php echo $configDetails['ctype']; ?>");
	$('#penable').val("<?php echo $configDetails['penable']; ?>");
</script>