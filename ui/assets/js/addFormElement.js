const MAX_TCP_CONNECTIONS = 2
$(function () {
    $('form #addIPPortBtn').on('click', function (e) {
        e.preventDefault()
        console.log('addipport  element clicked')
        const formId = $(this).closest('form').prop('id')

        appendIPPortElement(formId)
    })

    $('form #ipPortFieldDivGroup').on('click', '.deleteBtn', function (e) {
        e.preventDefault()
        console.log('deleteing')
        const id = $(this).prop('id')
        const formId = $(this).closest('form').prop('id')
        const connectionType = +$(
            `#${formId} select[name="connection_type"]`
        ).val()

        console.log($(`#${formId} select[name="connection_type"]`))
        console.log(formId)
        console.log($(`#${formId} #ipPortFieldDivGroup #ipPortRow_${id}`))

        $(`#${formId} #ipPortFieldDivGroup #ipPortRow_${id}`).remove()
        const totalIPPortRows = $(
            `#${formId} #ipPortFieldDivGroup > div`
        ).length

        console.log(connectionType)
        console.log(totalIPPortRows)
        if (connectionType === 2) {
            if (totalIPPortRows < 1) {
                appendIPPortElement(formId)
            } else if (totalIPPortRows < 2) {
                $(`#${formId} #addIPPortBtn`).show()
                $(`#${formId} div[id^=ipPortRow_2] input[id="ip2"]`).attr({
                    id: 'ip1',
                    name: 'ip1',
                })
                $(`#${formId} div[id^=ipPortRow_2] input[id="port2"]`).attr({
                    id: 'port1',
                    name: 'port1',
                })
                $(`#${formId} div[id^=ipPortRow_2]`).attr({
                    id: 'ipPortRow_1',
                    'data-id': '1',
                })
            }
        }
    })
})

/**
 * Returns id number  of ip and port element added
 * @param {*} formId
 * @returns
 */
function appendIPPortElement(formId) {
    let totalRows = $(`#${formId} #ipPortFieldDivGroup > div`).length
        ? +$(`#${formId} #ipPortFieldDivGroup > div:last-child`).data('id')
        : 0
    // let totalRows = $(`#${formId} #ipPortFieldDivGroup > div:last-child`).data(
    //     'id'
    // )
    //     ? +$(`#${formId} #ipPortFieldDivGroup > div:last-child`).data('id')
    //     : 0

    console.log(totalRows)
    if (totalRows >= MAX_TCP_CONNECTIONS) {
    }

    totalRows++

    // const htmlEle = `<div id="ipPortRow_${totalRows}" class="form-group" style="display:flex;align-items: center;" data-id="${totalRows}">
    // <div style="padding-right: 10px;">
    //     <input type="text" id="ip${totalRows}" pattern="\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}" class="form-control"  name="ip${totalRows}" placeholder="IP" required/>
    // </div>
    // <div style="padding-right: 10px;">
    //     <input type="number" id="port${totalRows}" min="1" max="65535" class="form-control" name="port${totalRows}" placeholder="Port" required/>
    // </div>
    // <div>
    //     <button id="${totalRows}" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
    // </div>
    // </div>`
    const htmlEle = `<div id="ipPortRow_${totalRows}" class="form-group" style="display:flex;align-items: center;" data-id="${totalRows}">
    <div style="padding-right: 10px;">
        <input type="text" id="ip${totalRows}" pattern="\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}" class="form-control"  name="ip${totalRows}" placeholder="IP" required/>
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="port${totalRows}" min="1" max="65535" class="form-control" name="port${totalRows}" placeholder="Port" required/>
    </div>
   
    </div>`
    // console.log(htmlEle)
    $(`#${formId} #ipPortFieldDivGroup`).append(htmlEle)

    console.log(totalRows)

    /* If total ip allowed is 2 rows then hide add mapping button else show*/
    if (totalRows >= 2) {
        $(`#${formId} #addIPPortBtn`).hide()
    } else {
        $(`#${formId} #addIPPortBtn`).show()
    }
    return totalRows
}

function removeAllIPPortElements(formId) {
    $(`#${formId} #ipPortFieldDivGroup`).empty()
}
