<?php
require_once 'controller/init.php';
require_once 'functions.php';

if (isset($_POST) && !empty($_POST['ajaxCall'])) {

    //if ajax call to reboot device
    if (strtolower($_POST['ajaxCall']) === "reboot") // you can write the variable name same as input name idas input in form element.
    {

        $result = rebootDevice(); //updates network configuration
    }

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
			<div class="col-md-3">
				<div class="box">
					<div class="box-body table-responsive">
						<h3 class="box-title text-danger">Do you want to reboot device?</h3>

							<div class="col-md-5">
								<a class="btn btn-block btn-success btn-lg" id="rebootbtn">Reboot</a>&nbsp;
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
<script>
	$('#rebootbtn').on("click", function () {
		if (confirm("Are you sure?")) {
			$.ajax({
				type: 'post',
				data: {
					"ajaxCall": "reboot"
				},
				success: function (result) {
					// console.log(result)
					alert('rebooted');


				},
			})
		}
	});
</script>
<script src="assets/js/network.js"></script>




</html>