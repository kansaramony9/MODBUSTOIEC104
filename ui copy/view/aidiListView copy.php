<?php
$th3 = "<tr><th>Row Id</th><th>Channel</th><th>GPIO No</th><th>Type</th><th>Description</th><th>Lower Limit</th><th>Upper Limit</th><th>Action</th></tr>";

$tr3 = "<tr>";
if (empty($deviceList)) {
    $tr3 = '';
}


foreach ($aidi_List as $rowid => $aidi) {


    if (strcmp(str_split($aidi["channel"], 2)[0], "AI") != 0) {
        // if (((int) str_contains( strtolower() ) $aidi['rowid']) > 4) {
        $tr3 .= "<td>" . $aidi['rowid'] . "</td><td>" . $aidi['channel'] . "</td><td>" . $aidi['gpio_no'] . "</td><td>" . $aidi['type'] . "</td><td>" . $aidi['description'] . "</td><td>" . $aidi['lower_limit'] . "</td><td>" . $aidi['upper_limit'] . "</td>
        <td><a  title='Edit1' data-toggle='modal' data-target='#editGPIOModal' data-backdrop='static' data-keyboard='false'  style='cursor: pointer;' onclick='getGPIODetails(\"" . $aidi['rowid'] . "\",\"editGPIOModalForm\")' >

            <i class='fa fa-edit' ></i></a>&nbsp;&nbsp;
        </td>";
        $tr3 .= "</tr>";
    } else {
        $tr3 .= "<td>" . $aidi['rowid'] . "</td><td>" . $aidi['channel'] . "</td><td>" . $aidi['gpio_no'] . "</td><td>" . $aidi['type'] . "</td><td>" . $aidi['description'] . "</td><td>" . $aidi['lower_limit'] . "</td><td>" . $aidi['upper_limit'] . "</td>
	<td><a  title='Edit' data-toggle='modal' data-target='#editaidiModal' data-backdrop='static' data-keyboard='false'  style='cursor: pointer;' onclick='getaidiDetails(\"" . $aidi['rowid'] . "\")' >

                         <i class='fa fa-edit' ></i></a>&nbsp;&nbsp;
						 </td>";
        $tr3 .= "</tr>";
    }
}
$tblView = "<table id='example2' class='table table-bordered table-striped'
												width='100%'>
												<thead> " . $th3 . "</thead>
												<tbody> " . $tr3 . "</tbody>
											</table>";
