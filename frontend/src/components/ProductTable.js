import React from "react";

export default function ProductTable({ products }) {
    return (
        <table border="1" style={{ width: "100%", marginTop: "20px" }}>
            <thead>
                <tr>
                    <th>ID</th>
                    <th>Name</th>
                    <th>Price</th>
                    <th>Quantity</th>
                </tr>
            </thead>
            <tbody>
                {products.map(p => (
                    <tr key={p.id}>
                        <td>{p.id}</td>
                        <td>{p.name}</td>
                        <td>{p.price}</td>
                        <td>{p.quantity}</td>
                    </tr>
                ))}
            </tbody>
        </table>
    );
}
