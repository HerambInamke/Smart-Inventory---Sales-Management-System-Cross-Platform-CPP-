const BASE_URL = "http://localhost:18080";

export async function fetchProducts() {
    const res = await fetch(`${BASE_URL}/products`);
    return res.json();
}

export async function addProduct(product) {
    const res = await fetch(`${BASE_URL}/products`, {
        method: "POST",
        headers: {"Content-Type": "application/json"},
        body: JSON.stringify(product)
    });
    return res.text();
}

export async function updateStock(id, quantity) {
    const res = await fetch(`${BASE_URL}/products/${id}`, {
        method: "PUT",
        headers: {"Content-Type": "application/json"},
        body: JSON.stringify({ quantity })
    });
    return res.text();
}

export async function processSale(id, quantity) {
    const res = await fetch(`${BASE_URL}/sales`, {
        method: "POST",
        headers: {"Content-Type": "application/json"},
        body: JSON.stringify({ id, quantity })
    });
    return res.text();
}
