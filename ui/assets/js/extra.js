/**
 * return array of values for given key
 * @param {JSON} items json array object
 * @param {string} searchKey key name to fetch from json object
 */
function getKeyByValue(items, searchKey) {
    let values = []
    if (items.prototype) {
        throw new Error('given object is not Object type')
    }

    $.each(items, function (key, item) {
        if (!item.hasOwnProperty(searchKey)) {
            throw new Error('Object has no such key ' + searchKey)
        }
        values.push(item[searchKey])
    })
    return values
}

/**
 * Returns array having elements not in common from both arrays (arr1 & arr2)
 * @param {*} arr1
 * @param {*} arr2
 * @returns
 */
function diffArray(arr1, arr2) {
    return arr1
        .concat(arr2)
        .filter(item => !arr1.includes(item) || !arr2.includes(item))
}

/**
 * REturns an array starting from @start to @end
 * @param {*} start
 * @param {*} end
 * @returns
 */
function range(start, end) {
    return Array(end - start + 1)
        .fill()
        .map((_, idx) => start + idx)
}

function sortAscending(arr) {
    return arr.sort((a, b) => a - b)
}
