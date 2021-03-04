<?php
require_once 'controller/init.php';
require_once 'controller/systemManagementController.php';
require_once 'functions.php';
require_once 'model/loginModel.php';

$loginModel = new LoginModel();
/* Ajax Calls handling */
if (isset($_POST) && !empty($_POST['ajaxCallSystemManagement'])) {

    //returns password to compare for new password
    if (strtolower($_POST['ajaxCallSystemManagement']) === "getpassword") {
        $result = json_encode($loginModel->getPassword($_SESSION['uname']));

        $_POST = array();

    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "changepassword") { //changes password
        $passwd = $_POST["newpass"];
        $result = $loginModel->updatePassword($_SESSION['uname'], $passwd);

        $_POST = array();

    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "getcurrentport") { //get current port
        $result = getCurrentPort();

        $_POST = array();

    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "setport") { //updates port
        $oldPort = $_POST["oldPort"];
        $newPort = $_POST["newPort"];
        $result = updatePort($oldPort, $newPort);

        $_POST = array();

    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "uploadfirmware") {
        //upload firmware file
        $array = $_FILES['firmwareFile'];

        $result = uploadFirmware($array);
    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "exportsettings") {
        //export settings
        $result = exportSettings();

    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "importsettings") {
        //uploads settings
        $array = $_FILES['importSettingsFile'];

        $result = importSettings($array);
    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "loadfactorysettings") {
        //loads factory settings
        $result = loadFactorySettings();
    }

    echo $result;
    exit(); //returns response to the ajax
}
$loginModel = new LoginModel();

$oldPort = getCurrentPort();
?>
<!DOCTYPE html>

<!-- Header -->
<?php include "layout/header.php";?>

<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


	<!-- Main content -->
	<section class="content">
		<!-----------------Change Password---------------------->
		<div class="box">
			<div class="box-header with-border">
				<h3 class="box-title">Change Password</h3>
			</div>
			<div class="box-body">
				<div class="row">
					<div class="col-md-12">
						<div class="box-body table-responsive">
							<div class="col-md-3">

							</div>
							<div class="col-md-6">

								<form id="changePasswordForm" method="post">

									<table class="table table-bordered table-striped" id="example4">
										<tr>
											<th>Username</th>
											<td class="setu">admin</td>
										</tr>

										<tr>
											<th>Type Old Password:</th>
											<td>
												<div class="form-group">
													<div class="input-group" id="show_hide_password">
														<input class="form-control" type="password" value=""
															name="oldpass" id="oldpass" maxlength="8" required>

														<div class="input-group-addon s">
															<i class="fa fa-eye-slash" id="togglePassword1"></i>
														</div>

													</div>
													<p class="text-red" id="oldPassErr"></p>

												</div>


											</td>
										</tr>
										<tr>
											<th>Type New Password:</th>
											<td>
												<div class="form-group">
													<div class="input-group" id="show_hide_password">
														<input type="password" class="form-control" value=""
															name="newpass" id="newpass" maxlength="8" required>
														<div class="input-group-addon">
															<i class="fa fa-eye-slash" id="togglePassword2"></i>
														</div>
													</div>
													<p class="text-red" id="newPassErr"></p>

												</div>

											</td>
										</tr>
										<tr>
											<th>Retype New Password:</th>
											<td>
												<div class="form-group">
													<div class="input-group" id="show_hide_password">
														<input type="password" class="form-control" type="password"
															value="" name="retypepass" id="retypepass" maxlength="8"
															required>
														<div class="input-group-addon">
															<i class="fa fa-eye-slash" id="togglePassword3"></i>

														</div>
													</div>
													<p class="text-red" id="retypeNewPassErr"></p>
												</div>
											</td>
										</tr>
									</table>
									<div class="col-md-3">
										<center><button class="btn btn-block btn-success btn-md"
												type="submit">Apply</button></center>
									</div>
									<div class="col-md-3">
										<center><input class="btn btn-block btn-success btn-md" type="reset"
												value="Cancel"></center>

									</div>
								</form>
							</div>
						</div>
					</div>
				</div>
			</div>
		</div>
		<!-------------Web Management Port Settings---------------->
		<div class="box">
			<div class="box-header with-border">
				<h3 class="box-title">Web Management Port Settings</h3>
			</div>
			<div class="box-body">
				<div class="row">
					<div class="col-md-12">
						<div class="box-body table-responsive">
							<div class="col-md-3"></div>
							<div class="col-md-6">

								<table class="table table-bordered table-striped" id="example5">
									<tr>
										<th>Current HTTP Port:</th>
										<td id="oldport"><?php echo $oldPort; ?></td>
									</tr>
									<tr>
										<th>Default HTTP Port (80) :</th>
										<td id="defaultport"><button class="btn btn-success"
												id="setDefaultPortButton">Set Default Port</button></td>
									</tr>
									<form id="setPortForm" method="post">
										<tr>
											<th>New HTTP Port:</th>
											<td><input type="number" name="http" value="" min="3000" max="65535"
													id="newHTTPPort" placeholder="Range: 3000 - 65535" required></td>
										</tr>
										<input type="hidden" id="reloadPageLink" name="reloadPageLink"
											value="<?php echo "http://" . $_SERVER["SERVER_ADDR"] . ":" . $_SERVER["SERVER_PORT"] . "/iec104/home.php"; ?>">

								</table>
								<div class="col-md-3">
									<center><button class="btn btn-block btn-success btn-md"
											type="submit">Apply</button></center>
								</div>
								<div class="col-md-3">
									<center><input class="btn btn-block btn-success btn-md" type="reset" value="Cancel">
									</center>

								</div>

								</form>

							</div>

							<div class="col-md-7" id="reloadPageRow">
								<p class="text-red pull-right">

								</p>
							</div>
							<div class="col-md-4" id="reloadPageRow">

								<p class="text-red">
									*After few seconds page will be redirected to new port.
							</div>
						</div>

					</div>
				</div>
			</div>
		</div>

		<!-------------Update Firmware---------------->
		<div class="box">
			<div class="box-header with-border">
				<h3 class="box-title">Update Firmware</h3>
			</div>
			<div class="box-body">
				<div class="row">
					<div class="col-md-12">
						<div class="box-body table-responsive">
							<div class="col-md-3"></div>
							<!--<form enctype = "multipart/form-data"  action = "controller/update_firmware.py" method = "post"> -->
							<form enctype="multipart/form-data" id="uploadFirmwareForm" method="post">

								<div class="col-md-6">
									<table class="table table-bordered table-striped" id="example6">
										<tr>
											<th>Select firmware to upload:</th>
											<td><input type="file" name="firmwareFile" id="uploadFirmwareFile"
													style="cursor:pointer" required>
											</td>
										</tr>
									</table>
									<div class="col-md-3">
										<center><button class="btn btn-block btn-success btn-md"
												type="submit">Apply</button>
										</center>
									</div>
									<div class="col-md-3">
										<center><input class="btn btn-block btn-success btn-md" type="reset"
												value="Cancel"></center>

									</div>

								</div>

							<div class="col-md-7" id="reloadPageRow">
								<p class="text-red pull-right">

								</p>
							</div>
								<div class="col-md-4" id="reloadPageRow">

								<p class="text-red">
									*After firmware update system will be logged out.
							</div>
							</form>
						</div>
					</div>
				</div>
			</div>
		</div>
		<!-------------Export Settings---------------->
		<div class="box">
			<div class="box-header with-border">
				<h3 class="box-title">Export Settings</h3>
			</div>
			<div class="box-body">
				<div class="row">
					<div class="col-md-12">
						<div class="box-body table-responsive">
							<div class="col-md-3"></div>
							<div class="col-md-6">
								<table class="table table-bordered table-striped" id="example7">
									<tr>
										<th>Export Button:</th>
										<td class="hover01" align="center">
											<!--<center class="red"><i class="fa fa-file-export" style='font-size:32px;color:#00a65a;cursor:pointer;' id="exporticon" onclick="exportt()"></i></center>-->
											<!--<button onclick="exportt()"><a href="dmesg.txt" download ></button>-->
											<!-- <img src="dist/img/export.png" alt="export" width="61" height="30" alt="Export Setting" onclick="exportt()" class="image"> -->
											<figure><a id="exportSettingsButton"><img src="dist/img/exportgreen.png"
														alt="export" style="cursor:pointer" width="65" height="35"
														alt="Export Setting" class="image"></a></figure>
										</td>
									</tr>
								</table>
							</div>
							<div class="col-md-7" id="reloadPageRow">
								<p class="text-red pull-right">

								</p>
							</div>
								<div class="col-md-4" id="reloadPageRow">

								<p class="text-red">
									*Exporting settings might take 1 or 2 minutes. Please don't reload.
							</div>
						</div>
					</div>
				</div>
			</div>
		</div>
		<!-------------Import Settings---------------->
		<div class="box">

			<div class="box-header with-border">
				<h3 class="box-title">Import Settings</h3>
			</div>
			<div class="box-body">
				<div class="row">
					<div class="col-md-12">
						<div class="box-body table-responsive">
							<div class="col-md-3"></div>
							<form enctype="multipart/form-data" id="importSettingsForm" method="post">
								<div class="col-md-6">
									<table class="table table-bordered table-striped" id="example8">
										<tr>
											<th>Settings file location:</th>
											<td><input type="file" style="cursor:pointer" name="importSettingsFile"
													id="importFile" required>
											</td>
										</tr>
									</table>
									<div class="col-md-3">
										<center><button class="btn btn-block btn-success btn-md"
												type="submit">Apply</button>
										</center>
									</div>
									<div class="col-md-3">
										<center><input class="btn btn-block btn-success btn-md" type="reset"
												value="Cancel"></center>

									</div>
								</div>
								<div class="col-md-7" id="reloadPageRow">
								<p class="text-red pull-right">

								</p>
							</div>
								<div class="col-md-4" id="reloadPageRow">

								<p class="text-red">
									*Importing settings might take few seconds.Please don't reload.
							</div>
							</form>
						</div>
					</div>
				</div>
			</div>

		</div>
		<!-------------Load Factory Defaults---------------->
		<div class="box">
			<div class="box-header with-border">
				<h3 class="box-title">Load Factory Defaults</h3>
			</div>
			<div class="box-body">
				<div class="row">
					<div class="col-md-12">
						<div class="box-body table-responsive">
							<div class="col-md-3"></div>
							<div class="col-md-6">
								<table class="table table-bordered table-striped" id="example9">
									<tr>
										<th>Load Defaults Button:</th>
										<td><button class="btn btn-block btn-success btn-md" type="submit"
												id="loadFactorySettingsButton">Load
												Default</button>
										</td>
									</tr>
								</table>
								<center></center>
							</div>
						</div>
						<div class="col-md-7" id="reloadPageRow">
								<p class="text-red pull-right">

								</p>
							</div>
								<div class="col-md-4" id="reloadPageRow">

								<p class="text-red">
									*Loading default settings might take while. Please don't reload.
							</div>
					</div>
				</div>
			</div>
		</div>

		<!-- <div class="row">
			<form id="networkForm" method="post">

			</form>
		</div> -->

	</section>
	<!-- /.content -->
</div>
<!-- /.content-wrapper -->
<!-- Modals -->

<?php include 'layout/footer.php';?>

<?php
include 'scrollupp.php';
?>



<script src="assets/js/system.js"></script>


</html>