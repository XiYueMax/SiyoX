package XiYue.SiyoX.Lite.data;

import java.io.File;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.StandardCopyOption;

public final class DiscoveryPack {
    public static final String ROOT_NAME = "netease_client_packs";
    public static final String PACK_NAME = "pack_4c2c8770c679c09d43675bf46f29fcae";
    private static final byte[] MANIFEST = ("{\"format_version\": 2, \"header\": {\"description\": \"vanilla_netease_dd41d45c\", \"min_engine_version\": [1, 18, 0], \"name\": \"vanilla_netease_dd41d45c\", \"uuid\": \"e67f738b-a098-5d76-8803-64c0d8c74eaf\", \"version\": [0, 0, 1]}, \"modules\": [{\"description\": \"vanilla_netease_dd41d45c\", \"type\": \"resources\", \"uuid\": \"e37f6b4a-f271-586d-a8fc-43849d4ab360\", \"version\": [0, 0, 1]}]}")
            .getBytes(StandardCharsets.UTF_8);

    private DiscoveryPack() {}

    public static File prepare(File gameDataDirectory) throws IOException {
        return prepareRoot(new File(gameDataDirectory, ROOT_NAME));
    }

    public static synchronized File prepareRoot(File suppliedRoot) throws IOException {
        if (!ROOT_NAME.equals(suppliedRoot.getName()) || Files.isSymbolicLink(suppliedRoot.toPath())) {
            throw new IOException("Invalid client pack root");
        }
        File root = suppliedRoot.getCanonicalFile();
        if (!root.isDirectory() && !root.mkdirs()) throw new IOException("Cannot create client pack root");
        File pack = new File(root, PACK_NAME);
        if (Files.isSymbolicLink(pack.toPath()) || (!pack.isDirectory() && !pack.mkdir())) {
            throw new IOException("Cannot create client resource pack");
        }
        forceWriteManifest(pack);
        return pack;
    }

    public static void writeManifest(File pack) throws IOException {
        File manifest = new File(pack, "manifest.json");
        if (Files.isSymbolicLink(manifest.toPath())) throw new IOException("Invalid client manifest path");
        if (!manifest.isFile() || manifest.length() == 0) {
            forceWriteManifest(pack);
        }
    }

    public static void forceWriteManifest(File pack) throws IOException {
        File manifest = new File(pack, "manifest.json");
        if (Files.isSymbolicLink(manifest.toPath())) throw new IOException("Invalid client manifest path");
        File temp = File.createTempFile(".manifest-", ".tmp", pack);
        try {
            Files.write(temp.toPath(), MANIFEST);
            Files.move(temp.toPath(), manifest.toPath(), StandardCopyOption.REPLACE_EXISTING);
        } finally {
            Files.deleteIfExists(temp.toPath());
        }
    }
}
