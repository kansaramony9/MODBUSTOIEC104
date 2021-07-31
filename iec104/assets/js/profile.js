//reloads table on modal submit
function refreshTable(modalID, tableHTMLDivID, tableID, tableHTML) {
    modalID !== '' && $('#' + modalID).modal('hide')

    $('#' + tableHTMLDivID).empty()
    $('#' + tableHTMLDivID).html(tableHTML)
    setDatatableProperty(tableID)
}

function setDatatableProperty(id) {
    var tbody = $('#' + id + ' tbody')

    // if () {
    //     $('#example2').DataTable({ data: [] })
    //     return
    // }
    tbody.children().length === 0
        ? $('#' + id).DataTable({ data: [] })
        : $('#' + id).DataTable({})
}

//clears form input values on modal hide or form submit for multiple modal selectors
$('#modbusDeviceAddModal, #addMapModal, #editMapModal').on(
    'hidden.bs.modal',
    function (data) {
        $(this).find('form')[0].reset() // finds form element from modal and resets
    }
)

$('window').on('load', function () {
    $('#doubleTypeRow').hide() //disabling Double-point selection on first page load for"Add Map"
    $('#edoubleTypeRow').hide() //disabling Double-point selection on first page load for"Add Map"
    $('#myDropdown .dropdown-menu').on({
        click: function (e) {
            e.stopPropagation()
        },
    })
})

$(function () {
    $('#myDropdown .dropdown-menu').on({
        click: function (e) {
            e.stopPropagation()
        },
    })

    // console.log($.fn.dataTable.isDataTable('#example2'))

    // if (!$.fn.dataTable.isDataTable($('#example1')[0])) {
    //     console.log('example1 is a datatable')
    // }

    // if (!$('#example1').DataTable().data().any()) {
    //     alert('Empty table')
    // }
    setDatatableProperty('modelSlaveTable')
})

/* Modbus Device Section starts */


//retrieves model slave info for given model
function getModelSlaveInfo(rwid) {
   console.log(rwid)

    //ajax call to get modbus device info for particular id
    $.ajax({
        dataType: 'json',
        type: 'post',
        // url: "editrow.php?rwid=" + rwid,  /* data is received from the page itself see $_POST condition in php */
        data: {
            getModelSlave: rwid,
        }, //
        success: function (result) {
            console.log(result)

            //assigning values to input elements for modbus edit modal for rwid
            $('#emcModelName').val(result['name'])
            $('#emcSlaveId').val(result['sid'])
            $('#emcModelNo').val(result['id'])

            //onFunctionTypeChange('eftype', 'edtype', 'ellimit', 'eulimit')
        },
    })
}

$(function () {

    // disabling page reload onform submit and adds modbus device
    $('#addModelSlaveConfigForm').on('submit', function (event) {
        event.preventDefault()

        //retrieves form value
        var formValues = $(this).serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxSlaveConfigCall',
            value: 'add',
        })

        console.log(formValues)
        
        //ajax call to add modbus device
        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues,
            success: function (data) {
   
                try {
                    let jsonData = JSON.parse(data);
                    refreshTable(
                        '',
                        'modelSlaveTableHTMLLocation',
                        'modelSlaveTable',
                        jsonData['ModelSlave_Table']
                    )   

                    alert("Added")
                    return
                } catch (e) {
                   
                }

                if (data === 'fail') {
                    alert('Could not add slaveId.')
                } else {
                    alert(data)
                }
               
            },
        })
    })
    // disabling page reload onform submit and adds modbus device
    $('#editModelSlaveModalForm').on('submit', function (event) {
        event.preventDefault()

        //retrieves form value
        var formValues = $(this).serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxSlaveConfigCall',
            value: 'edit',
        })

        console.log(formValues)

        //ajax call to add modbus device
        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues,
            success: function (data) {
                try {
                    let jsonData = JSON.parse(data);
                    alert("Updated")

                    refreshTable(
                        'modelSlaveEditModal',
                        'modelSlaveTableHTMLLocation',
                        'modelSlaveTable',
                        jsonData['ModelSlave_Table']
                    )   

                    return
                } catch (e) {
                   
                }

                if (data === 'fail') {
                    alert('Could not update.')
                } else {
                    alert(data)
                }
            },
        })
    })

   

})

function deleteModelSlave(sid) {


    console.log(sid)

    
    //ajax call to delete modbus device
    $.ajax({
        //dataType: "json", /* enable this to get json */
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxSlaveConfigCall: 'delete',
            sid: sid,
        },
        success: function (data) {
            try {
                let jsonData = JSON.parse(data);
                alert("Deleted")

                refreshTable(
                    'modelSlaveEditModal',
                    'modelSlaveTableHTMLLocation',
                    'modelSlaveTable',
                    jsonData['ModelSlave_Table']
                )   

                return
            } catch (e) {
               
            }

            if (data === 'fail') {
                alert('Could not update.')
            } else {
                alert(data)
            }
        },
    })
}
/* Modbus Device Section ends */

function closed() {
    window.location.href = 'profile.php'
}
